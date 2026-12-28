// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// The Mac's colour profiles of displays: none here.

#include <CoreGraphics/CoreGraphics.h>

typedef const struct ColorSyncProfile *ColorSyncProfileRef;
typedef const struct __CFNotificationCenter *CFNotificationCenterRef;
typedef CFStringRef CFNotificationName;
enum { CFNotificationSuspensionBehaviorDeliverImmediately = 4 };
#define kColorSyncDisplayDeviceProfilesNotification ((CFStringRef)0)
#define kColorSyncSigMediaWhitePointTag CFSTR("wtpt")
#define kColorSyncSigRedColorantTag CFSTR("rXYZ")
#define kColorSyncSigGreenColorantTag CFSTR("gXYZ")
#define kColorSyncSigBlueColorantTag CFSTR("bXYZ")
#define kColorSyncGenericRGBProfile CFSTR("com.apple.ColorSync.GenericRGB")
static inline CFNotificationCenterRef CFNotificationCenterGetDistributedCenter(void) { return 0; }
static inline void CFNotificationCenterAddObserver(CFNotificationCenterRef center, const void *observer,
                                                   void (*callback)(CFNotificationCenterRef, void *, CFNotificationName, const void *, CFDictionaryRef),
                                                   CFStringRef name, const void *object, CFIndex behavior) {
    (void)center; (void)observer; (void)callback; (void)name; (void)object; (void)behavior;
}
static inline ColorSyncProfileRef ColorSyncProfileCreateWithDisplayID(uint32_t display) { (void)display; return 0; }
static inline ColorSyncProfileRef ColorSyncProfileCreateWithName(CFStringRef name) { (void)name; return 0; }
static inline CFDataRef ColorSyncProfileCopyTag(ColorSyncProfileRef profile, CFStringRef tag) { (void)profile; (void)tag; return 0; }
