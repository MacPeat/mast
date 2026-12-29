// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// host/logs.c: what Mast writes for people to read. Its own lines go to standard error, or with MAST_TRACE_FILES to a file
// for each process in that folder. A program that stops with an exception nothing took leaves a report, which runtime/src/crash.rt
// writes the most of, in ~/Library/Logs/Mast. MAST_LOGS names another folder, and `none` turns reports off. They stay on the Mac:
// nothing sends them, and the user's folder and name aren't in them.
//
// A program that fails the same way again and again writes gigabytes in minutes. So of a process's file its beginning and its end
// stay once it is too long, and a folder of logs that is full takes no more files.

#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <pwd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/sysctl.h>
#include <time.h>
#include <unistd.h>
#include "include/mast.h"

// The newest reports that stay.
#define REPORTS 40

extern char bridge_unknown[1024];

static int log_fd = 2;
// The same file without O_APPEND, to shorten it, and its folder.
static _Atomic int whole_fd = -1;
static int folder_fd = -1;
static pthread_once_t log_once = PTHREAD_ONCE_INIT;

// The program's name, from the arguments of mast-host: container, resources, program.
extern char ***_NSGetArgv(void);
extern int *_NSGetArgc(void);
static void program_name(char *to, size_t room) {
    const char *path = *_NSGetArgc() > 3 ? (*_NSGetArgv())[3] : "mast", *slash = strrchr(path, '/');
    snprintf(to, room, "%s", slash ? slash + 1 : path);
    for (char *p = to; *p; p++) if ((unsigned char)*p < 32 || *p == ':') *p = '_';
}
static void folders(char *path) {
    for (char *p = path + 1; *p; p++) if (*p == '/') { *p = 0; mkdir(path, 0755); *p = '/'; }
    mkdir(path, 0755);
}

// The most of one file of a log, in bytes, or 0 for no limit: 128 MB, or what MAST_LOG_MOST says in MB.
static off_t most(void) {
    const char *given = getenv("MAST_LOG_MOST");
    long n = given && *given ? strtol(given, NULL, 10) : 128;
    return n > 0 && n < 1 << 20 ? (off_t)n << 20 : 0;
}
// What the logs in a folder take on the disk: `PROGRAM-ID.txt` and the engines'. A folder can have a person's own files too.
static off_t taken(int folder, void (*each)(int folder, const char *name, const struct stat *s)) {
    off_t all = 0;
    int f = openat(folder, ".", O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    DIR *d = f < 0 ? NULL : fdopendir(f);
    if (!d) { if (f >= 0) close(f); return 0; }
    struct dirent *e;
    struct stat s;
    while ((e = readdir(d))) {
        size_t l = strlen(e->d_name);
        const char *end = l > 4 ? e->d_name + l - 4 : "";
        if (strcmp(end, ".log") && (strcmp(end, ".txt") || end[-1] < '0' || end[-1] > '9')) continue;
        if (fstatat(folder, e->d_name, &s, AT_SYMLINK_NOFOLLOW) || !S_ISREG(s.st_mode)) continue;
        all += s.st_blocks * 512;
        if (each) each(folder, e->d_name, &s);
    }
    closedir(d);
    return all;
}
// The place after the first line's end from `at` on, or `at` when none is near.
static off_t line_after(int fd, off_t at) {
    char b[4096];
    ssize_t n = pread(fd, b, sizeof b, at);
    char *end = n > 0 ? memchr(b, '\n', (size_t)n) : NULL;
    return end ? at + (end - b) + 1 : at;
}
// Takes the middle out of this process's file: the first quarter of the most stays, and three eighths at the end. Threads that write
// meanwhile aren't stopped, as they can be in a handler of a signal: a few of their lines can be lost.
static void shorten(off_t limit) {
    static off_t start, left_out;
    static char part[1 << 20];
    char mark[120];
    struct stat s;
    int fd = whole_fd;
    if (fstat(fd, &s) || s.st_size <= limit) return;
    int first = !start;
    if (first) start = line_after(fd, limit / 4);
    const int width = 100;
    off_t from = line_after(fd, s.st_size - limit / 8 * 3), to = start + width;
    left_out += from - start - (first ? 0 : width);
    char said[100];
    snprintf(said, sizeof said, "mast: %lld bytes are left out here, for the log was too long", (long long)left_out);
    snprintf(mark, sizeof mark, "%-*s\n", width - 1, said);
    if (pwrite(fd, mark, (size_t)width, start) != width) return;
    ssize_t r;
    while ((r = pread(fd, part, sizeof part, from)) > 0) { if (pwrite(fd, part, (size_t)r, to) != r) break; from += r; to += r; }
    ftruncate(fd, to);
}
// The engines keep their place in the files that they write themselves, so those can't become shorter. The disk gets the middle back.
static void hollow(int folder, const char *name, const struct stat *s) {
    size_t l = strlen(name);
    off_t limit = most();
    if (l < 4 || strcmp(name + l - 4, ".log") || s->st_blocks * 512 <= limit) return;
    int fd = openat(folder, name, O_WRONLY | O_NOFOLLOW | O_CLOEXEC);
    if (fd < 0) return;
    off_t from = limit / 4 / 16384 * 16384, to = (s->st_size - limit / 8 * 3) / 16384 * 16384;
    struct fpunchhole hole = { .fp_offset = from, .fp_length = to - from };
    if (to > from) fcntl(fd, F_PUNCHHOLE, &hole);
    close(fd);
}
static void *keep_short(void *unused) {
    (void)unused;
    pthread_setname_np("mast log");
    off_t limit = most();
    for (unsigned i = 0;; i++) {
        usleep(250000);
        if (whole_fd < 0) continue;
        shorten(limit);
        if (i % 8 == 0 && getenv("MAST_WATCH")) taken(folder_fd, hollow);
    }
    return NULL;
}

static void open_log(void) {
    const char *folder = getenv("MAST_TRACE_FILES");
    if (!folder || !*folder) return;
    char name[256], path[2048];
    program_name(name, sizeof name);
    // A process that a game starts has the arguments of the first one, but this of its own.
    const char *watch = getenv("MAST_WATCH"), *game = getenv("MAST_GAME_PROGRAM");
    if (watch && game && *game) { snprintf(name, sizeof name, "%s", strrchr(game, '/') ? strrchr(game, '/') + 1 : game); }
    if (watch && *folder == '/') { snprintf(path, sizeof path, "%s", folder); folders(path); }
    snprintf(path, sizeof path, "%s/%s-%d.txt", folder, name, getpid());
    int in = open(folder, O_RDONLY | O_DIRECTORY | O_CLOEXEC);
    // A program that starts itself again and again makes a file each time. What it says then goes nowhere, for standard error can be
    // the file of the process that started it.
    if (most() && in >= 0 && taken(in, NULL) > 8 * most()) {
        dprintf(2, "mast: the logs in %s are full, so this program's isn't kept\n", folder);
        snprintf(path, sizeof path, "/dev/null");
    }
    int fd = open(path, O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC, 0600);
    if (fd < 0) { if (in >= 0) close(in); return; }
    log_fd = fd;
    folder_fd = in;
    if (strcmp(path, "/dev/null")) whole_fd = open(path, O_RDWR | O_CLOEXEC);
    // What the engines and macOS say goes to standard error, where nobody sees a game's that Steam started.
    if (watch) dup2(fd, 2);
}
// For a game that a person wants to know more of, see `watched` in runtime/src/choices.rt: from its start on.
// The thread that keeps the file short starts here, since the first line can come from a handler of a signal.
__attribute__((constructor)) static void watch(void) {
    if (getenv("MAST_WATCH")) pthread_once(&log_once, open_log);
    const char *folder = getenv("MAST_TRACE_FILES");
    pthread_t t;
    if (folder && *folder && most() && !pthread_create(&t, NULL, keep_short, NULL)) pthread_detach(t);
}
// One line of Mast's.
int64_t mast_log(const void *at, int64_t size) {
    pthread_once(&log_once, open_log);
    return write(log_fd, at, (size_t)size);
}

// For `mast trace`: what is started from now on writes its calls into files of this folder. `list` is MAST_TRACE's.
int64_t mast_trace_to(const char *folder, const char *list) {
    char path[2048];
    if (*folder == '/') snprintf(path, sizeof path, "%s", folder);
    else { char here[1024]; if (!getcwd(here, sizeof here)) return errno; snprintf(path, sizeof path, "%s/%s", here, folder); }
    folders(path);
    struct stat s;
    if (stat(path, &s) || !S_ISDIR(s.st_mode)) return ENOTDIR;
    setenv("MAST_TRACE_FILES", path, 1);
    setenv("MAST_TRACE", list && *list ? list : "*", 1);
    return 0;
}

// For `mast debug`: debugserver.exe starts the program that is started next, and serves on this port, see runtime/src/debugserver.rt.
int64_t mast_debug_on(const char *port) { return setenv("MAST_DEBUG_PORT", port, 1); }

static int newer(const void *a, const void *b) { return strcmp(*(char *const *)b, *(char *const *)a); }
// Names begin with the date, so that the last in order are the newest.
static void tidy(const char *folder) {
    DIR *d = opendir(folder);
    if (!d) return;
    char *names[1024];
    size_t n = 0;
    struct dirent *e;
    while ((e = readdir(d)) && n < 1024) {
        size_t l = strlen(e->d_name);
        if (l > 24 && e->d_name[4] == '-' && e->d_name[7] == '-' && !strcmp(e->d_name + l - 11, ".mast.crash")) names[n++] = strdup(e->d_name);
    }
    qsort(names, n, sizeof *names, newer);
    for (size_t i = 0; i < n; i++) { if (i >= REPORTS) unlinkat(dirfd(d), names[i], 0); free(names[i]); }
    closedir(d);
}

static void text_of(const char *name, char *to, size_t room) { size_t n = room; if (sysctlbyname(name, to, &n, NULL, 0)) snprintf(to, room, "?"); }

// Writes without the user's folder: `~` stands for it, and `user` for its name anywhere else in a path.
static void put(FILE *f, const char *at, size_t size) {
    const char *home = getenv("HOME");
    const struct passwd *who = getpwuid(getuid());
    size_t h = home ? strlen(home) : 0, u = who ? strlen(who->pw_name) : 0;
    for (size_t i = 0; i < size;) {
        if (h > 1 && size - i >= h && !memcmp(at + i, home, h)) { fputc('~', f); i += h; continue; }
        if (u > 2 && i && (at[i - 1] == '/' || at[i - 1] == '\\') && size - i > u && !strncasecmp(at + i, who->pw_name, u) && (at[i + u] == '/' || at[i + u] == '\\')) { fputs("user", f); i += u; continue; }
        fputc(at[i++], f);
    }
}

// Why a program can't start, for Mast.app and the apps in ~/Applications/Mast: they name a file in MAST_CANNOT_START, which each process
// that Windows programs start has too, and look at it. Without that name nobody wants to know.
int64_t mast_cannot_start(const char *line, int64_t size) {
    const char *path = getenv("MAST_CANNOT_START");
    if (!path || *path != '/') return 0;
    int fd = open(path, O_WRONLY | O_APPEND | O_NOFOLLOW | O_CLOEXEC);
    if (fd < 0) return errno;
    int64_t r = write(fd, line, (size_t)size) == size ? 0 : errno;
    close(fd);
    return r;
}

// The report of a crash. `told` is where its path goes, of 1024 bytes, or an empty text. 0, or an error number.
int64_t mast_crash_report(const char *body, int64_t size, char *told) {
    *told = 0;
    const char *given = getenv("MAST_LOGS"), *home = getenv("HOME");
    if (given && !strcmp(given, "none")) return 0;
    char folder[900], name[200], when[32], path[1024];
    if (given && *given) snprintf(folder, sizeof folder, "%s", given);
    else if (home && *home) snprintf(folder, sizeof folder, "%s/Library/Logs/Mast", home);
    else return ENOENT;
    folders(folder);
    program_name(name, sizeof name);
    time_t now = time(NULL);
    struct tm t;
    localtime_r(&now, &t);
    strftime(when, sizeof when, "%Y-%m-%d-%H%M%S", &t);
    snprintf(path, sizeof path, "%s/%s-%s-%d.mast.crash", folder, when, name, getpid());
    int fd = open(path, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
    if (fd < 0) return errno;
    FILE *f = fdopen(fd, "w");
    char model[64], chip[128], system[32], build[32];
    text_of("hw.model", model, sizeof model);
    text_of("machdep.cpu.brand_string", chip, sizeof chip);
    text_of("kern.osproductversion", system, sizeof system);
    text_of("kern.osversion", build, sizeof build);
    strftime(when, sizeof when, "%Y-%m-%d %H:%M:%S %z", &t);
    fprintf(f, "Mast's report of a program that stopped\n\nMast        %s\nMac         %s, %s\nmacOS       %s (%s)\nWhen        %s\n", mast_version(), chip, model, system, build, when);
    put(f, body, (size_t)size);
    if (*bridge_unknown) { fputs("\nThe Mac's code that it called, which no bridge describes\n", f); put(f, bridge_unknown, strlen(bridge_unknown)); fputc('\n', f); }
    fclose(f);
    tidy(folder);
    snprintf(told, 1024, "%s", path);
    return 0;
}
