// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// The threads of a Windows program, which on the Mac end with its process. Here each is known, and stops with the program: it
// gets a signal, whose handler ends it, wherever it is. Only between mast_ios_busy and mast_ios_free_to_stop does it go on until
// the second of these.
//
// The signal has one handler, the app's, for the threads of all programs, so what it needs of a thread's copy of Mast is in the
// thread's record: see ios/shared.h.

#include "ios/held.h"
#include "ios/bridges.h"
#include "ios/shared.h"

#include <errno.h>
#include <netdb.h>
#include <signal.h>
#include <stdlib.h>
#include <time.h>

extern void mast_thread_level(uint64_t level); // host/priority.c

typedef struct Thread {
    struct Thread *next;
    pthread_t self;
    void *(*run)(void *);
    void *with;
    volatile int busy, ready;
    volatile int *stopping;
    void (*gone)(struct Thread *);
} Thread;

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed = PTHREAD_COND_INITIALIZER;
static Thread *threads;
static int alive;
static volatile int stopping;
static pthread_key_t key;

static void gone(Thread *t) {
    t->ready = 0;
    pthread_mutex_lock(&lock);
    for (Thread **p = &threads; *p; p = &(*p)->next) if (*p == t) { *p = t->next; break; }
    if (!--alive) stopping = 0;
    pthread_cond_broadcast(&changed);
    pthread_mutex_unlock(&lock);
    free(t);
}
static void stop(int number) {
    Thread *t = pthread_getspecific(key);
    if (t && *t->stopping && t->ready && !t->busy) { t->ready = 0; pthread_exit(0); }
}
static void gone_from(void *thread) { ((Thread *)thread)->gone(thread); }
static void begin(void) {
    pthread_key_create(&key, gone_from);
    mast_ios_table.key = key;
    // Without SA_RESTART: a thread that waits in a call of the system's while it is busy comes back from there.
    struct sigaction ours = {.sa_handler = stop};
    sigaction(SIGUSR2, &ours, 0);
}
void mast_ios_threads(void) {
    static pthread_once_t once = PTHREAD_ONCE_INIT;
    if (mast_ios_copy) key = mast_ios_shared->key; else pthread_once(&once, begin);
}

void mast_ios_busy(void) { Thread *t = pthread_getspecific(key); if (t) t->busy++; }
void mast_ios_free_to_stop(void) { Thread *t = pthread_getspecific(key); if (t && !--t->busy) stop(0); }
int mast_ios_not_busy(void) {
    Thread *t = pthread_getspecific(key);
    int times = t ? t->busy : 0;
    if (t) t->busy = 0;
    return times;
}
void mast_ios_busy_again(int times) { Thread *t = pthread_getspecific(key); if (t) t->busy = times; }

// These the runtime calls without its lock, and they have locks of their own, or the system's, which a thread stopped in them would keep.
void mast_ios_thread_level(uint64_t level) {
    mast_ios_busy();
    mast_thread_level(level);
    mast_ios_free_to_stop();
}
int mast_ios_getaddrinfo(const char *name, const char *service, const struct addrinfo *hints, struct addrinfo **found) {
    mast_ios_busy();
    int r = getaddrinfo(name, service, hints, found);
    mast_ios_free_to_stop();
    return r;
}
int mast_ios_getnameinfo(const struct sockaddr *at, socklen_t size, char *name, socklen_t names, char *service, socklen_t services, int flags) {
    mast_ios_busy();
    int r = getnameinfo(at, size, name, names, service, services, flags);
    mast_ios_free_to_stop();
    return r;
}

static void *first(void *thread) {
    Thread *t = thread;
    pthread_setspecific(key, t);
    // It has the mask of the thread that made it, which may be one of the app's.
    sigset_t none;
    sigemptyset(&none);
    pthread_sigmask(SIG_SETMASK, &none, 0);
    t->ready = 1;
    stop(0);
    return t->run(t->with);
}
int mast_ios_thread(pthread_t *to, const pthread_attr_t *how, void *(*run)(void *), void *with) {
    mast_ios_busy();
    Thread *t = calloc(1, sizeof *t);
    int error = EAGAIN;
    if (t) {
        t->run = run;
        t->with = with;
        t->stopping = &stopping;
        t->gone = gone;
        // `gone` can't come before the record is complete, as it wants the lock.
        pthread_mutex_lock(&lock);
        if (!stopping) error = pthread_create(&t->self, how, first, t);
        if (!error) { *to = t->self; t->next = threads; threads = t; alive++; }
        pthread_mutex_unlock(&lock);
        if (error) free(t);
    }
    mast_ios_free_to_stop();
    return error;
}

// Threads that aren't the program's: see ios/bridges.h. Each has its depth in the record that `visit` has.
typedef struct { int depth; } Visitor;
static int visitors, programs;
static pthread_key_t visit;
static pthread_once_t visit_made = PTHREAD_ONCE_INIT;
static void leaves(void *visitor) {
    if (((Visitor *)visitor)->depth) { pthread_mutex_lock(&lock); visitors--; pthread_mutex_unlock(&lock); }
    free(visitor);
}
static void make_visit(void) { pthread_key_create(&visit, leaves); }
int mast_ios_program(void) { return programs; }
int mast_ios_visit(void) {
    if (pthread_getspecific(key)) return 1;
    pthread_once(&visit_made, make_visit);
    Visitor *v = pthread_getspecific(visit);
    if (!v && (v = calloc(1, sizeof *v))) pthread_setspecific(visit, v);
    if (!v) return 0;
    if (!v->depth) {
        pthread_mutex_lock(&lock);
        int here = alive && !stopping;
        visitors += here;
        pthread_mutex_unlock(&lock);
        if (!here) return 0;
    }
    v->depth++;
    return 1;
}
void mast_ios_leave(void) {
    Visitor *v = pthread_getspecific(key) ? 0 : pthread_getspecific(visit);
    if (!v || --v->depth) return;
    pthread_mutex_lock(&lock);
    visitors--;
    pthread_mutex_unlock(&lock);
}
int mast_ios_no_visitors(void) {
    int left = 1;
    for (int tries = 0; left && tries < 3000; tries++) {
        pthread_mutex_lock(&lock);
        left = visitors;
        if (!left) programs++;
        pthread_mutex_unlock(&lock);
        if (left) nanosleep(&(struct timespec){0, 1000000}, 0);
    }
    return !left;
}
pthread_key_t mast_ios_visitors_key(void (*ends)(void *)) {
    static pthread_key_t made;
    static int is_made;
    if (!is_made) is_made = !pthread_key_create(&made, ends);
    return made;
}

// One that waits in an engine is woken by that, and ends here: ios/ends.c.
static void end_here(void) {
    Thread *t = pthread_getspecific(key);
    if (t && t->ready) { t->ready = 0; pthread_exit(0); }
}
// None of the others is in the runtime, whose lock this one has: each runs the program's code, sleeps, or waits for the lock.
int mast_ios_stop_threads(void) {
    pthread_mutex_lock(&lock);
    stopping = 1;
    for (int tries = 0; alive > 1 && tries < 2000; tries++) {
        mast_ios_shared->engines_leave(mast_ios_copy, end_here);
        for (Thread *t = threads; t; t = t->next) if (!pthread_equal(t->self, pthread_self())) pthread_kill(t->self, SIGUSR2);
        pthread_mutex_unlock(&lock);
        nanosleep(&(struct timespec){0, 1000000}, 0);
        pthread_mutex_lock(&lock);
    }
    int none = alive == 1;
    pthread_mutex_unlock(&lock);
    return none;
}
int mast_ios_no_threads(int wait) {
    pthread_mutex_lock(&lock);
    while (wait && alive) pthread_cond_wait(&changed, &lock);
    int none = !alive;
    pthread_mutex_unlock(&lock);
    return none;
}
