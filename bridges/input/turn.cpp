// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// See turn.hpp. The lock goes with its process, however that ends. A program that wants a turn writes itself into the file, and a
// notification of the Mac's wakes the others.
#include <fcntl.h>
#include <notify.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "turn.hpp"

namespace turn {
namespace {

struct Asked { uint64_t when; int32_t who, begins; };
constexpr char CHANGED[] = "framework.mast.controllers";
// Milliseconds: how long a request counts, how long one that gave way waits, how long one begins, and how long it then keeps its turn.
constexpr uint64_t GOOD = 2000, REST = 1000, BEGINS = 300, KEEPS = 5000;

std::string path;
bool (*in_front)();
int file = -1, token = -1;
bool have, said;
uint64_t began, since, asked, rests, looked;
dispatch_semaphore_t changed;

// The same clock in all processes.
uint64_t now() { return clock_gettime_nsec_np(CLOCK_MONOTONIC_RAW) / 1000000; }
void tell() { notify_post(CHANGED); }
// Whether the file is open, and whether it is another one than before: one that was deleted isn't what the others open.
bool open_file(bool &other) {
    struct stat a, b;
    other = false;
    if (file >= 0 && !fstat(file, &a) && !stat(path.c_str(), &b) && a.st_ino == b.st_ino && a.st_dev == b.st_dev) return true;
    if (file >= 0) close(file);
    file = open(path.c_str(), O_RDWR | O_CREAT | O_CLOEXEC, 0600);
    other = true;
    return file >= 0;
}
void ask(bool begins) {
    Asked a = { now(), getpid(), begins };
    if (pwrite(file, &a, sizeof a, 0) != sizeof a) return;
    asked = a.when;
    tell();
}

} // namespace

void start(const std::string &shared, bool (*front)()) {
    path = shared; in_front = front;
    began = now();
    changed = dispatch_semaphore_create(0);
    dispatch_semaphore_t s = changed;
    if (!path.empty() && notify_register_dispatch(CHANGED, &token, dispatch_get_global_queue(QOS_CLASS_USER_INTERACTIVE, 0), ^(int) { dispatch_semaphore_signal(s); }) != NOTIFY_STATUS_OK) token = -1;
}
static bool look(uint64_t t) {
    bool other;
    if (!open_file(other)) return true;
    if (have) {
        if (other && flock(file, LOCK_EX | LOCK_NB)) return false;
        Asked a = {};
        if (pread(file, &a, sizeof a, 0) != sizeof a || a.who == getpid() || a.when <= since || a.when > t || t - a.when > GOOD) return true;
        // Only one that begins and the one in front ask.
        if (!a.begins && t - began < KEEPS) return true;
        rests = t + REST;
        return false;
    }
    if (t < rests) return false;
    if (!flock(file, LOCK_EX | LOCK_NB)) { have = true; since = t; return true; }
    bool begins = t - began < BEGINS;
    if (t - asked >= (begins ? 100 : 250) && (begins || in_front())) ask(begins);
    return false;
}
bool ours() {
    if (path.empty()) return true;
    // The thread comes by a thousand times in a second while a controller is open.
    if (uint64_t t = now(); t - looked >= 20) { looked = t; said = look(t); }
    return said;
}
void over() {
    if (!have) return;
    have = false;
    flock(file, LOCK_UN);
    tell();
}
void wait(uint32_t milliseconds) {
    if (!changed || milliseconds < 20) { usleep(milliseconds * 1000); return; }
    dispatch_semaphore_wait(changed, dispatch_time(DISPATCH_TIME_NOW, milliseconds * static_cast<int64_t>(NSEC_PER_MSEC)));
    while (!dispatch_semaphore_wait(changed, DISPATCH_TIME_NOW)) {}
}
bool settled() { return path.empty() || have || now() - began >= BEGINS; }

} // namespace turn
