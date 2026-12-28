// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// Local sockets between the programs of the app, which are Windows' named pipes among other things. This is the app's alone, see
// ios/shared.h. A program may ask which other one is at the end of a pipe, and the system would say the app: so it is written down
// here which program listens at a name and which connected to it, in the order in which accept gives them.

#include "ios/held.h"
#include "ios/shared.h"

#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/un.h>
#include <unistd.h>

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
// By the socket's inode, which all of its descriptors have. The oldest are forgotten.
enum { MOST = 4096 };
static struct { uint64_t socket; int id; } known[MOST];
static unsigned count;
// Programs that listen, and those that connected and weren't accepted yet, the oldest first. Names are those in the session's folder.
typedef struct Name { struct Name *next; int id, listens; char name[]; } Name;
static Name *names;

static uint64_t socket_of(int fd) { struct stat s; return fstat(fd, &s) ? 0 : (uint64_t)s.st_ino; }
static void know(int fd, int id) { known[count % MOST].socket = socket_of(fd); known[count++ % MOST].id = id; }
// The first one's place, or that after the last.
static Name **find(const char *name, int listens) {
    Name **p = &names;
    while (*p && ((*p)->listens != listens || strcmp((*p)->name, name))) p = &(*p)->next;
    return p;
}
static int drop(const char *name, int listens) {
    Name **p = find(name, listens), *n = *p;
    int id = n ? n->id : 0;
    if (n) { *p = n->next; free(n); }
    return id;
}
static void add(const char *name, int id, int listens) {
    size_t size = strlen(name) + 1;
    Name *n = malloc(sizeof *n + size), **p = &names;
    if (!n) return;
    *n = (Name){0, id, listens};
    memcpy(n->name, name, size);
    while (*p) p = &(*p)->next;
    *p = n;
}

// A path that an address has no room for: the socket gets its name alone, as seen from its folder. The app's own folder is another for
// that moment, which no program looks at: they name all of theirs by whole paths or from a folder that is open.
static int call(int fd, const char *path, const char *name, int connects) {
    struct sockaddr_un to = {.sun_family = AF_UNIX, .sun_len = sizeof to};
    char folder[1024];
    int far = strlen(path) >= sizeof to.sun_path, before = -1, r = -1;
    if (strlen(name) >= sizeof to.sun_path || (size_t)(name - path) >= sizeof folder) { errno = ENAMETOOLONG; return -1; }
    strcpy(to.sun_path, far ? name : path);
    memcpy(folder, path, (size_t)(name - path));
    folder[name - path] = 0;
    if (far) before = open(".", O_RDONLY | O_CLOEXEC);
    if (!far || !chdir(folder)) r = connects ? connect(fd, (struct sockaddr *)&to, sizeof to) : bind(fd, (struct sockaddr *)&to, sizeof to);
    int error = errno;
    if (far && (before < 0 || fchdir(before))) chdir("/");
    if (before >= 0) close(before);
    errno = error;
    return r;
}
int mast_ios_reach(int id, int fd, const char *path, int connects) {
    const char *slash = strrchr(path, '/'), *name = slash ? slash + 1 : path;
    mast_ios_busy();
    pthread_mutex_lock(&lock);
    int r = call(fd, path, name, connects), error = errno;
    if (!r && connects) {
        Name *server = *find(name, 1);
        know(fd, server ? server->id : 0);
        add(name, id, 0);
    } else if (!r) {
        drop(name, 1);
        while (drop(name, 0)) {}
        add(name, id, 1);
    }
    pthread_mutex_unlock(&lock);
    mast_ios_free_to_stop();
    errno = error;
    return r;
}
void mast_ios_meets(int fd, int id) {
    mast_ios_busy();
    pthread_mutex_lock(&lock);
    know(fd, id);
    pthread_mutex_unlock(&lock);
    mast_ios_free_to_stop();
}
void mast_ios_accepted(int fd) {
    struct sockaddr_un here;
    socklen_t size = sizeof here;
    memset(&here, 0, sizeof here);
    if (getsockname(fd, (struct sockaddr *)&here, &size) || here.sun_family != AF_UNIX) return;
    char path[sizeof here.sun_path + 1] = "";
    memcpy(path, here.sun_path, sizeof here.sun_path);
    const char *slash = strrchr(path, '/');
    mast_ios_busy();
    pthread_mutex_lock(&lock);
    know(fd, drop(slash ? slash + 1 : path, 0));
    pthread_mutex_unlock(&lock);
    mast_ios_free_to_stop();
}
int mast_ios_peer(int fd) {
    uint64_t socket = socket_of(fd);
    int id = 0;
    mast_ios_busy();
    pthread_mutex_lock(&lock);
    for (unsigned i = 0; socket && i < MOST; i++) if (known[i].socket == socket) id = known[i].id;
    pthread_mutex_unlock(&lock);
    mast_ios_free_to_stop();
    return id;
}
