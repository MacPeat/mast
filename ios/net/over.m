// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// What bridges/net leaves with the system, which goes on without a thread of the engine's own: connections and the watches
// over the network and its proxies. These stand before the system's functions of the same names, for this
// library alone, and know what has to be let go when the program has ended (ios/ends.c), so that nothing of the old
// program calls into the library that the next one gets.
#include <dispatch/dispatch.h>
#include <dlfcn.h>
#include <notify.h>
#include <pthread.h>
#include <stdlib.h>
#include <Foundation/Foundation.h>
#include <Network/Network.h>

extern nw_connection_t nw_retain(nw_connection_t);
extern void nw_release(nw_connection_t);

#define REAL(name) ({ static __typeof__(&name) real; if (!real) real = (__typeof__(&name))dlsym(RTLD_DEFAULT, #name); real; })

typedef enum { CONNECTION, MONITOR, WATCH } Kind;
typedef struct Left {
    struct Left *next;
    Kind kind;
    void *what;                         // it is kept until it is over
    int token;                          // of a WATCH
    int started;                        // a CONNECTION that wasn't has nothing to say
    dispatch_queue_t queue;             // where it calls
    dispatch_semaphore_t over;          // of a CONNECTION: it has said its last word
} Left;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static Left *all;

static Left *of(Kind kind, const void *what) { for (Left *l = all; l; l = l->next) if (l->kind == kind && l->what == what) return l; return 0; }
static Left *made(Kind kind, const void *what) {
    pthread_mutex_lock(&lock);
    Left *l = of(kind, what);
    if (!l && (l = calloc(1, sizeof *l))) {
        *l = (Left){ all, kind, (void *)what };
        if (kind == CONNECTION) l->over = dispatch_semaphore_create(0);
        all = l;
    }
    pthread_mutex_unlock(&lock);
    return l;
}
// A connection is known from its start to its last state, "cancelled". A receive or a send that is told of that later
// touches only what was made for that connection, and none of the library's own data.
void nw_connection_set_state_changed_handler(nw_connection_t c, void (^handler)(nw_connection_state_t state, nw_error_t error)) {
    Left *l = made(CONNECTION, (const void *)c);
    if (!l) return REAL(nw_connection_set_state_changed_handler)(c, handler);
    dispatch_semaphore_t over = l->over;
    REAL(nw_connection_set_state_changed_handler)(c, ^(nw_connection_state_t state, nw_error_t e) {
        handler(state, e);
        if (state != nw_connection_state_cancelled) return;
        pthread_mutex_lock(&lock);
        int known = 0;
        for (Left **at = &all; *at; at = &(*at)->next) if (*at == l) { *at = l->next; known = 1; break; }
        pthread_mutex_unlock(&lock);
        // mast_engine_over has it, if it isn't in the list any more.
        if (known) { nw_release(c); dispatch_release(over); free(l); } else dispatch_semaphore_signal(over);
    });
    nw_retain(c);
}
void nw_connection_start(nw_connection_t c) {
    pthread_mutex_lock(&lock);
    Left *l = of(CONNECTION, (const void *)c);
    if (l) l->started = 1;
    pthread_mutex_unlock(&lock);
    REAL(nw_connection_start)(c);
}

void nw_path_monitor_set_queue(nw_path_monitor_t m, dispatch_queue_t queue) {
    Left *l = made(MONITOR, (const void *)m);
    if (l) { dispatch_retain(queue); l->queue = queue; }
    REAL(nw_path_monitor_set_queue)(m, queue);
}
uint32_t notify_register_dispatch(const char *name, int *token, dispatch_queue_t queue, void (^handler)(int token)) {
    dispatch_queue_t own = dispatch_queue_create("mast.net.watch", 0);
    uint32_t e = REAL(notify_register_dispatch)(name, token, own, handler);
    Left *l = e ? 0 : made(WATCH, own);
    if (l) { l->token = *token; l->queue = own; }
    return e;
}
int mast_engine_over(void) {
    pthread_mutex_lock(&lock);
    Left *mine = all;
    all = 0;
    pthread_mutex_unlock(&lock);
    int good = 1;
    for (Left *l = mine; l; l = l->next) if (l->kind == CONNECTION) nw_connection_cancel((nw_connection_t)l->what);
    // First the connections: what still waits for one goes on then.
    for (Left *l = mine; l; l = l->next) if (l->kind == CONNECTION && l->started && dispatch_semaphore_wait(l->over, dispatch_time(DISPATCH_TIME_NOW, NSEC_PER_SEC))) good = 0;
    for (Left *l = mine; l; l = l->next) {
        if (l->kind == MONITOR) nw_path_monitor_cancel((nw_path_monitor_t)l->what);
        if (l->kind == WATCH) notify_cancel(l->token);
        // A call that runs now ends first, and no other comes after it.
        if (l->queue) dispatch_sync(l->queue, ^{});
    }
    return good;
}
