// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// ios/build.sh puts this before host/tape.c, through which the runtime asks the system: what a program gets from there is noted,
// so that it can be given back, see ios/held.c. The system's own headers come first, as they have these names too.

#include <dirent.h>
#include <fcntl.h>
#include <stdlib.h>
#include <sys/event.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <unistd.h>
#include <util.h>
#include "ios/held.h"

#define malloc mast_ios_malloc
#define calloc mast_ios_calloc
#define realloc mast_ios_realloc
#define posix_memalign mast_ios_posix_memalign
#define free mast_ios_free
#define munmap mast_ios_munmap
#define close mast_ios_close
#define closedir mast_ios_closedir
#define dup mast_ios_dup
#define pipe mast_ios_pipe
#define socketpair mast_ios_socketpair
#define socket mast_ios_socket
#define accept mast_ios_accept
#define kqueue mast_ios_kqueue
#define openpty mast_ios_openpty
#define recvmsg mast_ios_recvmsg
