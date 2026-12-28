// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What host/draw.c uses of ImageIO, declared after Apple's documentation.
#include <CoreGraphics/CoreGraphics.h>
typedef struct CGImageSource *CGImageSourceRef;
CGImageSourceRef CGImageSourceCreateWithData(CFDataRef, CFDictionaryRef);
CGImageRef CGImageSourceCreateImageAtIndex(CGImageSourceRef, size_t, CFDictionaryRef);
