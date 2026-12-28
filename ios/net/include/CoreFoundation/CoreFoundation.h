// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What bridges/net uses of Core Foundation beside what the declarations for Mullion have.
#include_next <CoreFoundation/CoreFoundation.h>

typedef const struct __CFArray *CFArrayRef;
typedef struct __CFArray *CFMutableArrayRef;
typedef struct __CFError *CFErrorRef;
typedef const struct __CFURL *CFURLRef;
typedef const struct __CFDate *CFDateRef;
typedef double CFAbsoluteTime;
__BEGIN_DECLS
extern const CFAllocatorRef kCFAllocatorNull;
typedef struct { CFIndex version; const void *retain, *release, *text, *equal; } CFArrayCallBacks;
extern const CFArrayCallBacks kCFTypeArrayCallBacks;
CFDataRef CFDataCreate(CFAllocatorRef, const UInt8 *, CFIndex);
CFDataRef CFDataCreateWithBytesNoCopy(CFAllocatorRef, const UInt8 *, CFIndex, CFAllocatorRef);
CFArrayRef CFArrayCreate(CFAllocatorRef, const void **, CFIndex, const CFArrayCallBacks *);
CFIndex CFArrayGetCount(CFArrayRef);
const void *CFArrayGetValueAtIndex(CFArrayRef, CFIndex);
void CFArrayAppendValue(CFMutableArrayRef, const void *);
CFAbsoluteTime CFAbsoluteTimeGetCurrent(void);
CFIndex CFErrorGetCode(CFErrorRef);
int32_t CFRunLoopRunInMode(CFRunLoopMode, CFTimeInterval, Boolean);
void CFRunLoopSourceInvalidate(CFRunLoopSourceRef);
__END_DECLS
