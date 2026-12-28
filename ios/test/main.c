// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// main CONTAINER RESOURCES PROGRAM [ARGUMENTS] [+ PROGRAM [ARGUMENTS]]...: runs one program after another with ios/entry.c, in
// place of an app. The last one's exit code is this one's, and how they ran goes to standard error. After each, the app has to have as
// many descriptors open as after the first one.

#include "ios/ios.h"
#include "ios/jit.h"

#include <fcntl.h>
#include <stdio.h>
#include <string.h>

static int descriptors(void) {
    int n = 0;
    for (int i = 0; i < 4096; i++) n += fcntl(i, F_GETFD) != -1;
    return n;
}

int main(int count, char **arguments) {
    if (count < 4) return 2;
    int status = 0, open = 0;
    for (int at = 3; at < count;) {
        int more = 1;
        while (at + more < count && strcmp(arguments[at + more], "+")) more++;
        int error = mast_ios_run(arguments[1], arguments[2], arguments[at], more - 1, (const char *const *)arguments + at + 1, &status);
        if (error) { fprintf(stderr, "main: error %d\n", error); return 125; }
        if (mast_ios_others()) { fprintf(stderr, "main: %d programs run that others started\n", mast_ios_others()); return 125; }
        int now = descriptors();
        if (open && now != open) { fprintf(stderr, "main: %d descriptors are open, and %d were\n", now, open); return 125; }
        open = now;
        at += more + 1;
    }
    int why = mast_ios_get_jit();
    if (why) fprintf(stderr, "main: interpreted, %d in ios/jit.h\n", why);
    else fprintf(stderr, "main: translated, %u accesses across 16 bytes\n", mast_ios_crossings());
    return status;
}
