// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// Other processes, as the runtime asks the system for them: here they are programs in copies of Mast, see ios/shared.h. ios/build.sh
// gives the runtime these functions in place of the system's.

#include "ios/held.h"
#include "ios/shared.h"

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <unistd.h>

const MastShared *mast_ios_shared = &mast_ios_table;
int mast_ios_copy;
__attribute__((visibility("default"))) void mast_ios_join(const MastShared *shared, int copy, MastCopy *to) {
    mast_ios_shared = shared;
    mast_ios_copy = copy;
    mast_ios_threads();
    *to = mast_ios_own;
}

// posix_spawn's list of what the new process has open, which the system doesn't let anyone read. `other` says that there was
// something in it that a copy can't do: a terminal of its own is one.
typedef struct { int other, from[MAST_HANDED]; } Actions;
int mast_ios_actions_init(Actions **list) {
    if (!(*list = mast_ios_malloc(sizeof **list))) return ENOMEM;
    (*list)->other = 0;
    for (int i = 0; i < MAST_HANDED; i++) (*list)->from[i] = -1;
    return 0;
}
int mast_ios_actions_destroy(Actions **list) { mast_ios_free(*list); return 0; }
int mast_ios_actions_adddup2(Actions **list, int from, int to) {
    if (to < 0 || to >= MAST_HANDED) return (*list)->other = EBADF;
    (*list)->from[to] = from;
    return 0;
}
int mast_ios_actions_other(Actions **list) { return (*list)->other = ENOTSUP; }

// The path is that of the Mac's helper, which a copy is instead.
int mast_ios_spawn(pid_t *id, const char *path, void *const *list, const void *attributes, char *const arguments[], char *const environment[]) {
    const Actions *a = *list;
    int real[MAST_HANDED], error = a->other;
    // The runtime also asks for one that only translates a program for its next start: ios/entry.c keeps no such code.
    for (char *const *e = environment; *e; e++) if (!strcmp(*e, "MAST_TRANSLATE=1")) error = ENOTSUP;
    if (error) return error;
    mast_ios_busy();
    for (int i = 0; i < MAST_HANDED; i++) {
        real[i] = a->from[i] < 0 || error ? -1 : fcntl(mast_ios_real(a->from[i]), F_DUPFD_CLOEXEC, MAST_HANDED);
        if (a->from[i] >= 0 && real[i] < 0 && !error) error = errno;
    }
    if (!error) error = mast_ios_shared->spawn(mast_ios_copy, id, arguments, environment, real);
    if (error) for (int i = 0; i < MAST_HANDED; i++) if (real[i] >= 0) close(real[i]);
    mast_ios_free_to_stop();
    return error;
}
pid_t mast_ios_waitpid(pid_t id, int *status, int options) { return mast_ios_shared->wait(id, status, options); }
// iOS counts the processor's time for the whole app only.
pid_t mast_ios_wait4(pid_t id, int *status, int options, struct rusage *used) {
    if (used) memset(used, 0, sizeof *used);
    return mast_ios_shared->wait(id, status, options);
}
int mast_ios_kill(pid_t id, int number) { return mast_ios_shared->kill(id, number); }
pid_t mast_ios_getpid(void) { return mast_ios_shared->id(mast_ios_copy); }

// host/share.c: programs wake each other by memory that they share, which works as between processes. Only the end of one is no
// process's end.
extern uint64_t mast_mac_share_word(uint64_t what, uint64_t a, uint64_t b, uint64_t c);
uint64_t mast_share_word(uint64_t what, uint64_t a, uint64_t b, uint64_t c) {
    if (what != 3) return mast_mac_share_word(what, a, b, c);
    mast_ios_shared->tell_end(mast_ios_copy, (int)a, (uint32_t *)b, (uint32_t *)c);
    return 1;
}

// What programs share is in a folder of the session's, whose sockets have addresses of 104 bytes at most. So the runtime takes
// /tmp for it if the folder for temporary files has a long path (`session` in runtime/src/mac.rt), as every app's has on iOS, where
// /tmp can't be written. Here its files are in the app's folder all the same.
const char *mast_ios_session_path(const char *path, char *room) {
    const char *folder = mast_ios_getenv("TMPDIR");
    if (strncmp(path, "/tmp/mast-", 10) || !folder || strlen(folder) < 56) return path;
    return snprintf(room, PATH_MAX, "%s%s", folder, path + 4) < PATH_MAX ? room : path;
}
int mast_ios_mkdir(const char *path, mode_t mode) {
    char room[PATH_MAX];
    return mkdir(mast_ios_session_path(path, room), mode);
}
static int reach(int fd, const struct sockaddr *to, socklen_t size, int connects) {
    char path[sizeof ((struct sockaddr_un *)0)->sun_path + 1] = "", room[PATH_MAX];
    size_t start = offsetof(struct sockaddr_un, sun_path);
    fd = mast_ios_real(fd);
    if (!to || size <= start || size - start >= sizeof path || to->sa_family != AF_UNIX) return connects ? connect(fd, to, size) : bind(fd, to, size);
    memcpy(path, (const char *)to + start, size - start);
    return mast_ios_shared->reach(mast_ios_getpid(), fd, mast_ios_session_path(path, room), connects);
}
int mast_ios_bind(int fd, const struct sockaddr *to, socklen_t size) { return reach(fd, to, size, 0); }
int mast_ios_connect(int fd, const struct sockaddr *to, socklen_t size) { return reach(fd, to, size, 1); }
int mast_ios_getsockopt(int fd, int level, int what, void *to, socklen_t *size) {
    fd = mast_ios_real(fd);
    if (level != SOL_LOCAL || what != LOCAL_PEERPID || *size < sizeof(int)) return getsockopt(fd, level, what, to, size);
    *(int *)to = mast_ios_shared->peer(fd);
    *size = sizeof(int);
    return 0;
}
