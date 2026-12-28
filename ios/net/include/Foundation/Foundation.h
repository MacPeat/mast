// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What bridges/net uses of Foundation beside what the declarations for Mullion have.
#include <CoreFoundation/CoreFoundation.h>
#include_next <Foundation/Foundation.h>

@interface NSURL (Net)
+ (instancetype)URLWithString:(NSString *)text;
@end
#if __has_feature(objc_arc)
static inline id CFBridgingRelease(CFTypeRef __attribute__((cf_consumed)) object) { return (__bridge_transfer id)object; }
static inline CFTypeRef __attribute__((cf_returns_retained)) CFBridgingRetain(id object) { return (__bridge_retained CFTypeRef)object; }
#endif
@interface NSNumber (Net)
@property (readonly) int intValue;
@end
@interface NSString (Net)
@property (readonly) int intValue;
@end
