// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// The threads of a Windows program, which on the Mac end with its process. Here each is known, and stops with the program: it
// gets a signal, whose handler ends it, wherever it is. Only between mast_ios_busy and mast_ios_free_to_stop does it go on until
// the second of these.
//
// The signal has one handler, the app's, for the threads of all programs, so what it needs of a thread's copy of Mast is in the
// thread's record: see ios/shared.h.

#include "ios/held.h"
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

// None of the others is in the runtime, whose lock this one has: each runs the program's code, sleeps, or waits for the lock.
int mast_ios_stop_threads(void) {
    pthread_mutex_lock(&lock);
    stopping = 1;
    for (int tries = 0; alive > 1 && tries < 2000; tries++) {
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
