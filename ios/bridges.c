// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// What host/bridge.c needs on iOS: the engines' libraries, and that no thread of a program's is stopped within native code. ios/build.sh
// has host/bridge.c and host/bridge-narrow.c call the functions here in place of those in their names. There are no windows yet.

#include "ios/bridges.h"
#include "ios/held.h"
#include "ios/shared.h"
#include "host/bridge.h"
#include "include/mbi.h"

#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// On the Mac each program is a process and loads an engine for itself. Here a library is there once for the app, and keeps what it knows
// of one program: its devices, its threads, the program's addresses. So a program has a library to itself, and an app brings as many
// as it wants programs that use the engine at a time: libmullion.dylib, libmullion-2.dylib and so on in Frameworks. This is the
// app's alone, as ios/broker.c is.
//
// When the program has ended, the next one gets the library as if it had just been loaded. ios/ends.c, which is linked into it, sees to
// that. If it can't, or the library hasn't got that file, then the library stays with the program that is gone.
typedef struct {
    char name[48];
    int copy;               // of Mast's, whose program has it, or one of these
    void *library;
    void (*begin)(void), (*leave)(void (*)(void));
    int (*end)(int);
} Engine;
enum { NOBODYS = -1, SPENT = -2 };
static Engine engines[64];
static int engine_count;
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static int has(const Engine *e, int copy, const char *name) { return e->copy == copy && !strcmp(e->name, name); }
// `name` is the library's without .dylib.
void *mast_ios_engine(int copy, const char *name) {
    void *library = 0;
    int i = 0, before = 0;
    pthread_mutex_lock(&lock);
    while (i < engine_count && !has(&engines[i], copy, name)) i++;
    if (i < engine_count) library = engines[i].library;
    else {
        for (i = 0; i < engine_count && !has(&engines[i], NOBODYS, name); i++) before += !strcmp(engines[i].name, name);
        Engine *e = &engines[i];
        if (i == engine_count && i < (int)(sizeof engines / sizeof *engines) && strlen(name) < sizeof e->name) {
            char path[128], number[12] = "";
            if (before) snprintf(number, sizeof number, "-%d", before + 1);
            snprintf(path, sizeof path, "@executable_path/Frameworks/%s%s.dylib", name, number);
            if ((e->library = dlopen(path, RTLD_NOW | RTLD_LOCAL))) {
                strcpy(e->name, name);
                e->begin = (void (*)(void))dlsym(e->library, "mast_engine_begin");
                e->leave = (void (*)(void (*)(void)))dlsym(e->library, "mast_engine_leave");
                e->end = (int (*)(int))dlsym(e->library, "mast_engine_end");
                engine_count++;
            }
        }
        if (i < engine_count) {
            e->copy = copy;
            if (e->begin) e->begin();
            library = e->library;
        }
    }
    pthread_mutex_unlock(&lock);
    return library;
}
void mast_ios_engines_leave(int copy, void (*end)(void)) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < engine_count; i++) if (engines[i].copy == copy && engines[i].leave) engines[i].leave(end);
    pthread_mutex_unlock(&lock);
}
void mast_ios_engines_back(int copy) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < engine_count; i++) if (engines[i].copy == copy) engines[i].copy = engines[i].end && engines[i].end(2000) ? NOBODYS : SPENT;
    pthread_mutex_unlock(&lock);
}

// host/bridge.c asks for FOLDER/libNAME.dylib, where FOLDER is the bridge's in the resources.
static const char *said;
void *mast_ios_dlopen(const char *path, int how) {
    const char *file = strrchr(path, '/'), *end = strrchr(path, '.');
    char name[48];
    size_t size = file && end > file ? (size_t)(end - file) - 1 : sizeof name;
    if (size >= sizeof name) { said = "its library has no name that an app's can have"; return 0; }
    memcpy(name, file + 1, size);
    name[size] = 0;
    mast_ios_busy();
    void *library = mast_ios_shared->engine(mast_ios_copy, name);
    mast_ios_free_to_stop();
    if (!library) said = "the app has none of it, or as many programs use it as the app has";
    return library;
}
char *mast_ios_dlerror(void) { return (char *)said; }

// A thread in native code may hold locks of the system's, which the app goes on to use, so the program's end doesn't stop it there. While
// it is back in the program's code, or waits as the runtime does, it does.
extern void mast_native_invoke(void *function, uint64_t *registers, const void *stack, size_t size); // host/native.s
void mast_ios_native_invoke(void *function, uint64_t *registers, const void *stack, size_t size) {
    mast_ios_busy();
    mast_native_invoke(function, registers, stack, size);
    mast_ios_free_to_stop();
}
extern uint64_t mast_bridge_ask(uint64_t thread, uint64_t what, uint64_t a, uint64_t b, uint64_t c, uint64_t d);
uint64_t mast_ios_bridge_ask(uint64_t thread, uint64_t what, uint64_t a, uint64_t b, uint64_t c, uint64_t d) {
    if (what != ASK_CALL && what != ASK_WAIT) return mast_bridge_ask(thread, what, a, b, c, d);
    int times = mast_ios_not_busy();
    uint64_t r = mast_bridge_ask(thread, what, a, b, c, d);
    mast_ios_busy_again(times);
    return r;
}
// The thread that ends the program has the runtime's lock until all others are gone, so one that waits for it can be stopped where it
// waits. One without it is busy: it loads a library, starts an engine or reads what a function wants, and has locks of the system's, such
// as malloc's, that would never be free again. Engines take the lock first and give it back then, the runtime the other way round, and both
// come out even.
extern void mast_runtime_lock(void), mast_runtime_unlock(void);
void mast_ios_bridge_lock(void) {
    int times = mast_ios_not_busy();
    mast_runtime_lock();
    mast_ios_busy_again(times - 1);
}
void mast_ios_bridge_unlock(void) {
    mast_ios_busy();
    mast_runtime_unlock();
}

// host/bridge-ui.m's part. No window is found, and no display.
static mbi_status window_info(mbi_hwnd window, mbi_window *out) { return MBI_NOT_FOUND; }
static void *window_layer(mbi_hwnd window) { return 0; }
static mbi_status layer_configure(mbi_hwnd window, const mbi_layer_config *config) { return MBI_NOT_FOUND; }
static mbi_status window_events(mbi_hwnd window, mbi_window_callback callback, void *context) { return MBI_NOT_FOUND; }
static void window_events_end(mbi_hwnd window, mbi_window_callback callback, void *context) {}
static mbi_status window_full_screen(mbi_hwnd window, int on, const mbi_display_mode *mode) { return MBI_NOT_FOUND; }
static mbi_status window_resize(mbi_hwnd window, uint32_t width, uint32_t height) { return MBI_NOT_FOUND; }
static mbi_status wait_for_refresh(mbi_hwnd window, uint64_t *time) { return MBI_NOT_FOUND; }
static mbi_status display_info(uint32_t number, mbi_display *out) { return MBI_NOT_FOUND; }
static mbi_status display_mode(uint32_t number, uint32_t mode, mbi_display_mode *out) { return MBI_NOT_FOUND; }
static mbi_status display_wait(uint32_t number, uint64_t *time) { return MBI_NOT_FOUND; }
static mbi_status input_events(mbi_input_callback callback, void *context) { return MBI_FAILED; }
static void input_events_end(mbi_input_callback callback, void *context) {}
static void input_exclusive(uint32_t devices) {}
void mast_bridge_ui(mbi_host *host) {
    host->window_info = window_info;
    host->window_layer = window_layer;
    host->layer_configure = layer_configure;
    host->window_events = window_events;
    host->window_events_end = window_events_end;
    host->window_full_screen = window_full_screen;
    host->window_resize = window_resize;
    host->wait_for_refresh = wait_for_refresh;
    host->display_info = display_info;
    host->display_mode = display_mode;
    host->display_wait = display_wait;
    host->input_events = input_events;
    host->input_events_end = input_events_end;
    host->input_exclusive = input_exclusive;
}
// Nor does an engine of another process draw in one: host/remote.m.
uint64_t mast_bridge_window_event(uint64_t thread, uint64_t window, uint64_t event) { return 0; }
uint64_t mast_remote_show(uint64_t thread, uint64_t window, uint64_t number) { return 0; }
void mast_remote_serve(const char *name) {}
