// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// The descriptors, allocations and mappings that the runtime has for a program, and the signals that it asked for.
// ios/build.sh gives the runtime these functions in place of the system's, so that all of it goes when the program ends and
// the app goes on.

#include "ios/held.h"

#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <sys/event.h>
#include <sys/mman.h>
#include <unistd.h>

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static void enter(void) { mast_ios_busy(); pthread_mutex_lock(&lock); }
static void leave(void) { pthread_mutex_unlock(&lock); mast_ios_free_to_stop(); }

// As many as host/priority.c asks the system for. One above them isn't noted and stays open.
#define MOST 65536
static uint8_t held[MOST];

static int hold(int fd) {
    if (fd >= 0 && fd < MOST) __atomic_store_n(&held[fd], 1, __ATOMIC_RELAXED);
    return fd;
}
// A descriptor that comes from a call, which a stopped thread leaves with EINTR.
#define HOLD(call) ({ mast_ios_busy(); int fd_ = hold(call); mast_ios_free_to_stop(); fd_; })
static int both(int r, int *fds) {
    if (!r) { hold(fds[0]); hold(fds[1]); }
    return r;
}
int mast_ios_open(const char *path, int flags, ...) {
    va_list rest;
    va_start(rest, flags);
    int mode = flags & O_CREAT ? va_arg(rest, int) : 0;
    va_end(rest);
    return HOLD(open(path, flags, mode));
}
int mast_ios_openat(int folder, const char *path, int flags, ...) {
    va_list rest;
    va_start(rest, flags);
    int mode = flags & O_CREAT ? va_arg(rest, int) : 0;
    va_end(rest);
    return HOLD(openat(folder, path, flags, mode));
}
int mast_ios_fcntl(int fd, int what, ...) {
    va_list rest;
    va_start(rest, what);
    void *with = va_arg(rest, void *);
    va_end(rest);
    if (what == F_DUPFD || what == F_DUPFD_CLOEXEC) return HOLD(fcntl(fd, what, with));
    return fcntl(fd, what, with);
}
int mast_ios_dup(int fd) { return HOLD(dup(fd)); }
int mast_ios_socket(int family, int kind, int protocol) { return HOLD(socket(family, kind, protocol)); }
int mast_ios_accept(int fd, struct sockaddr *from, socklen_t *size) { return HOLD(accept(fd, from, size)); }
int mast_ios_kqueue(void) { return HOLD(kqueue()); }
int mast_ios_pipe(int *fds) { mast_ios_busy(); int r = both(pipe(fds), fds); mast_ios_free_to_stop(); return r; }
int mast_ios_socketpair(int family, int kind, int protocol, int *fds) {
    mast_ios_busy();
    int r = both(socketpair(family, kind, protocol, fds), fds);
    mast_ios_free_to_stop();
    return r;
}
extern int openpty(int *main, int *other, char *name, void *settings, void *size); // ios/stubs.c
int mast_ios_openpty(int *main, int *other, char *name, void *settings, void *size) {
    mast_ios_busy();
    int r = openpty(main, other, name, settings, size);
    if (!r) { hold(*main); hold(*other); }
    mast_ios_free_to_stop();
    return r;
}
// Descriptors come in a message too.
ssize_t mast_ios_recvmsg(int fd, struct msghdr *message, int flags) {
    mast_ios_busy();
    ssize_t r = recvmsg(fd, message, flags);
    if (r >= 0) for (struct cmsghdr *c = CMSG_FIRSTHDR(message); c; c = CMSG_NXTHDR(message, c)) {
        if (c->cmsg_level != SOL_SOCKET || c->cmsg_type != SCM_RIGHTS) continue;
        for (size_t at = CMSG_LEN(0); at + sizeof(int) <= c->cmsg_len; at += sizeof(int)) hold(*(int *)((char *)c + at));
    }
    mast_ios_free_to_stop();
    return r;
}
// One that isn't the program's, such as the app's standard output, stays open.
static int let_go(int fd) { return fd < 0 || fd >= MOST || __atomic_exchange_n(&held[fd], 0, __ATOMIC_RELAXED); }
int mast_ios_close(int fd) {
    mast_ios_busy();
    int r = let_go(fd) ? close(fd) : 0;
    mast_ios_free_to_stop();
    return r;
}
int mast_ios_closedir(DIR *folder) {
    mast_ios_busy();
    let_go(dirfd(folder));
    int r = closedir(folder);
    mast_ios_free_to_stop();
    return r;
}

// Each allocation has this before it, and `all` is where the system has it from.
typedef struct Piece { struct Piece *next, *before; void *all; size_t size; } Piece;
static Piece pieces = {.next = &pieces, .before = &pieces};
static void *piece(size_t whole, size_t size, int zeros) {
    size_t before = whole > sizeof(Piece) ? whole : sizeof(Piece);
    void *all = 0;
    if (size > SIZE_MAX - before) { errno = ENOMEM; return 0; }
    enter();
    if (whole) { if (posix_memalign(&all, whole, before + size)) all = 0; }
    else all = zeros ? calloc(1, before + size) : malloc(before + size);
    Piece *p = 0;
    if (all) {
        p = (Piece *)((char *)all + before) - 1;
        *p = (Piece){pieces.next, &pieces, all, size};
        pieces.next->before = p;
        pieces.next = p;
    }
    leave();
    return p ? p + 1 : 0;
}
void *mast_ios_malloc(size_t size) { return piece(0, size, 0); }
void *mast_ios_calloc(size_t count, size_t size) {
    size_t all;
    if (__builtin_mul_overflow(count, size, &all)) { errno = ENOMEM; return 0; }
    return piece(0, all, 1);
}
int mast_ios_posix_memalign(void **to, size_t whole, size_t size) { return (*to = piece(whole, size, 0)) ? 0 : ENOMEM; }
void mast_ios_free(void *at) {
    if (!at) return;
    Piece *p = (Piece *)at - 1;
    enter();
    p->next->before = p->before;
    p->before->next = p->next;
    free(p->all);
    leave();
}
void *mast_ios_realloc(void *at, size_t size) {
    if (!at) return mast_ios_malloc(size);
    Piece *p = (Piece *)at - 1;
    if (p->all == p) {
        if (size > SIZE_MAX - sizeof(Piece)) { errno = ENOMEM; return 0; }
        enter();
        Piece *q = realloc(p, sizeof(Piece) + size);
        if (q) { q->next->before = q->before->next = q; q->all = q; q->size = size; }
        leave();
        return q ? q + 1 : 0;
    }
    void *to = mast_ios_malloc(size);
    if (!to) return 0;
    memcpy(to, at, p->size < size ? p->size : size);
    mast_ios_free(at);
    return to;
}

typedef struct { uint64_t at, size; } Map;
static Map *maps;
static size_t count, room;
static void put(uint64_t at, uint64_t size) {
    if (count == room) {
        Map *more = realloc(maps, (room * 2 + 64) * sizeof *more);
        if (!more) return;
        maps = more;
        room = room * 2 + 64;
    }
    maps[count++] = (Map){at, size};
}
static uint64_t pages(uint64_t size) { return (size + 0x3FFF) & ~0x3FFFull; }
void mast_ios_keep_map(void *at, size_t size) { enter(); put((uint64_t)at, pages(size)); leave(); }
int mast_ios_munmap(void *address, size_t size) {
    uint64_t at = (uint64_t)address, end = at + pages(size);
    enter();
    int r = munmap(address, size);
    for (size_t i = 0; !r && i < count;) {
        Map m = maps[i];
        if (m.at >= end || m.at + m.size <= at) { i++; continue; }
        maps[i] = maps[--count];
        if (m.at < at) put(m.at, at - m.at);
        if (m.at + m.size > end) put(end, m.at + m.size - end);
    }
    leave();
    return r;
}

// The runtime ignores signals that it hears of in another way. How they were before the first program asked.
static struct sigaction before[NSIG];
static uint32_t asked;
void *mast_ios_signal(int number, void *what) {
    if (number > 0 && number < NSIG && !(asked >> number & 1)) { sigaction(number, 0, &before[number]); asked |= 1u << number; }
    return (void *)signal(number, (void (*)(int))what);
}

void mast_ios_give_back(void) {
    enter();
    for (int fd = 0; fd < MOST; fd++) if (held[fd]) { held[fd] = 0; close(fd); }
    while (pieces.next != &pieces) { Piece *p = pieces.next; pieces.next = p->next; free(p->all); }
    pieces.before = &pieces;
    for (size_t i = 0; i < count; i++) munmap((void *)maps[i].at, maps[i].size);
    count = 0;
    for (int i = 1; i < NSIG; i++) if (asked >> i & 1) sigaction(i, &before[i], 0);
    asked = 0;
    leave();
}
