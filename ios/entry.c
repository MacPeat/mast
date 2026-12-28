// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// What host/entry.s is on the Mac: runs one Windows program. iOS gives an app one process, so the program runs on threads of
// the app's, and its end isn't the process's: whoever started it gets its exit code. Its threads are stopped, what it held is
// given back, and the runtime's state becomes what it was before, so that the next program finds a process like a new one.
// One program runs at a time.

#include "ios.h"
#include "held.h"
#include "jit.h"

#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

extern uint64_t mast_start(uint64_t count, uint64_t arguments, uint64_t environment), mast_own_places(void), mast_runtime_lock(void);
extern void mast_tape_start(uint64_t *arguments);
extern char **environ;

// All that the runtime can write of its own: ios/build.sh puts it into a section by itself.
extern char state_start[] __asm("section$start$__DATA$__mast"), state_end[] __asm("section$end$__DATA$__mast");
static char *state;

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed = PTHREAD_COND_INITIALIZER;
static int running, stopping, ended, code;
static int left; // threads of the last program that didn't stop
static const char *given[64];
static uint64_t count;

static void tidy(void) {
    mast_ios_give_back();
    mast_ios_empty_guest();
    memcpy(state_start, state, state_end - state_start);
}

// The runtime ends the program: ios/build.sh gives it this for _exit. The thread has the runtime's lock.
void mast_ios_exit(int status) {
    mast_ios_busy();
    pthread_mutex_lock(&lock);
    int first = !stopping;
    if (first) { stopping = 1; code = status; }
    pthread_mutex_unlock(&lock);
    if (first) {
        left = !mast_ios_stop_threads();
        if (!left) tidy();
        pthread_mutex_lock(&lock);
        ended = 1;
        pthread_cond_broadcast(&changed);
        pthread_mutex_unlock(&lock);
    }
    pthread_exit(0);
}

// iOS doesn't give a thread the memory ordering of x86, as host/entry.s asks for it: see ios/jit.c.
static void *guest(void *unused) {
    uint64_t arguments[] = {count, (uint64_t)given, (uint64_t)environ};
    mast_tape_start(arguments);
    mast_runtime_lock();
    mast_start(arguments[0], arguments[1], arguments[2]);
    mast_ios_exit(126);
    return unused;
}

// The empty folders of the system's, which don't come along when an app is signed: in the container, over the others.
static void make_folders(const char *container, const char *resources) {
    char path[2048], line[1024];
    snprintf(path, sizeof path, "%s/folders", resources);
    FILE *f = fopen(path, "r");
    if (!f) return;
    mkdir(container, 0700);
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (!*line) continue;
        size_t start = strlen(container) + 1;
        if (start + strlen(line) >= sizeof path) continue;
        snprintf(path, sizeof path, "%s/%s", container, line);
        for (char *p = path + start; *p; p++) if (*p == '/') { *p = 0; mkdir(path, 0700); *p = '/'; }
        mkdir(path, 0700);
    }
    fclose(f);
}

static int translating = 1;
void mast_ios_translate(int on) { translating = on; }

// What has to be there before the first program. 0, or an error number.
static int prepare(void) {
    // Without places the runtime would take the Mac's.
    if (!mast_own_places()) return ENOMEM;
    if (state) return 0;
    if (!(state = malloc(state_end - state_start))) return ENOMEM;
    memcpy(state, state_start, state_end - state_start);
    return 0;
}
static int run(const char *container, const char *resources, const char *program, int more, const char *const *arguments, int *status) {
    int error = prepare();
    if (error) return error;
    if (translating && !mast_ios_get_jit()) {
        char budget[24];
        snprintf(budget, sizeof budget, "%u", mast_ios_code_budget());
        unsetenv("MAST_INTERPRET");
        setenv("MAST_CODE_CACHE", budget, 1);
        // Code isn't kept for a program's next start: `crossing` in ios/jit.c changes it, to jumps that hold for this one alone.
        setenv("MAST_TRANSLATIONS", "/dev/null", 1);
    } else setenv("MAST_INTERPRET", "1", 1);
    make_folders(container, resources);
    ended = stopping = 0;
    count = 0;
    given[count++] = "mast-host";
    given[count++] = container;
    given[count++] = resources;
    given[count++] = program;
    given[count++] = "";  // the folder that it starts in: the program's own
    given[count++] = "-"; // no pipe for the exit code
    for (int i = 0; i < more; i++) given[count++] = arguments[i];
    given[count] = 0;
    pthread_attr_t a;
    pthread_t thread;
    pthread_attr_init(&a);
    // The runtime's frames are large, see host/entry.s.
    pthread_attr_setstacksize(&a, 0x4000000);
    pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED);
    error = mast_ios_thread(&thread, &a, guest, 0);
    pthread_attr_destroy(&a);
    if (error) return error;
    pthread_mutex_lock(&lock);
    while (!ended) pthread_cond_wait(&changed, &lock);
    pthread_mutex_unlock(&lock);
    if (!left) mast_ios_no_threads(1);
    *status = code;
    return 0;
}
int mast_ios_run(const char *container, const char *resources, const char *program, int more, const char *const *arguments, int *status) {
    if (more < 0 || more > 57) return EINVAL;
    pthread_mutex_lock(&lock);
    // Threads that the last program left may be gone by now.
    if (left && !running && mast_ios_no_threads(0)) { left = 0; tidy(); }
    int no = running || left;
    if (!no) running = 1;
    pthread_mutex_unlock(&lock);
    if (no) return EBUSY;
    int error = run(container, resources, program, more, arguments, status);
    pthread_mutex_lock(&lock);
    running = 0;
    pthread_mutex_unlock(&lock);
    return error;
}
