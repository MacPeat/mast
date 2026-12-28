// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// A bridge for ios/test/bridged.c that does what an engine does and iOS makes hard: it has a thread that never ends, calls the program
// from there, and one of the program's threads waits in it when the program ends. Each program has to find the library as just loaded.

#include "include/mbi.h"

#include <pthread.h>
#include <stddef.h>
#include <unistd.h>

typedef int (*Function)(int);
typedef struct Object { const struct { void *unknown[3]; int (*add)(struct Object *, int); } *methods; } Object;

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t changed = PTHREAD_COND_INITIALIZER;
static Function asked;
static int calls, given, answer, waiting;

static void *works(void *unused) {
    pthread_mutex_lock(&lock);
    for (;;) {
        while (!asked) pthread_cond_wait(&changed, &lock);
        answer = asked(given);
        asked = NULL;
        pthread_cond_broadcast(&changed);
    }
}
// How many calls there were, this one with them.
static int count(void) { return ++calls; }
static int from_thread(Function function, int value) {
    static pthread_t worker;
    pthread_mutex_lock(&lock);
    if (!worker) pthread_create(&worker, NULL, works, NULL);
    given = value;
    asked = function;
    pthread_cond_broadcast(&changed);
    while (asked) pthread_cond_wait(&changed, &lock);
    int r = answer;
    pthread_mutex_unlock(&lock);
    return r;
}
static int by_object(Object *object, int value) { return object->methods->add(object, value); }
static void wait_for_ever(void) {
    pthread_mutex_lock(&lock);
    waiting = 1;
    for (;;) pthread_cond_wait(&changed, &lock);
}
static int is_waiting(void) { return waiting; }
static const mbi_host *host;
// The window has a layer from now on, and is as wide as this says.
static int layer(uint64_t window) {
    mbi_window about = {sizeof about};
    return host->window_layer(window) && !host->window_info(window, &about) ? about.width : -1;
}

static const mbi_function methods[] = {{"QueryInterface", "ipqQ", 0}, {"AddRef", "Ip", 0}, {"Release", "Ip", 0}, {"Add", "ipi", 0}};
static const mbi_interface interface = {{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x72}, "IAdds", methods, 4};
static const void *const takes[] = {"ii"}, *const has[] = {&interface};
static const mbi_export exports[] = {
    {"Count", count, "i", 0, 0}, {"FromThread", from_thread, "ici", takes, 0}, {"ByObject", by_object, "iOi", has, 0},
    {"WaitForEver", wait_for_ever, "v", 0, 0}, {"IsWaiting", is_waiting, "i", 0, 0},
    {"Layer", layer, "ip", 0, 0}};
static const mbi_module modules[] = {{"mbiengine.dll", exports, sizeof exports / sizeof *exports, "1.0"}};
static mbi_status attach(const mbi_host *h) { host = h; return h->abi_version == MBI_ABI_VERSION ? MBI_OK : MBI_FAILED; }
static const mbi_bridge bridge = {MBI_ABI_VERSION, sizeof bridge, "engine", "1.0", "AGPL-3.0-only", modules, 1, &interface, 1, attach, NULL, NULL, 0};
__attribute__((visibility("default"))) const mbi_bridge *mbi_bridge_entry(void) { return &bridge; }

// For ios/ends.c: nothing goes on but that thread.
int mast_engine_over(void) { return 1; }
