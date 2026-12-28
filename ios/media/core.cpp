// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// bridges/media/core.cpp, which has FFmpeg's functions from ios/media/over.c, see there.

#include <dlfcn.h>
extern "C" void *mast_media_symbol(void *library, const char *name);
#define dlsym mast_media_symbol
#include "../../bridges/media/core.cpp"
#undef dlsym
