// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What host/ and ios/ use of Core Foundation, declared after Apple's documentation, so that ios/build.sh needs no SDK of Apple's.
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned char Boolean;
typedef uint8_t UInt8;
typedef uint16_t UniChar, CGGlyph;
typedef long CFIndex;
typedef unsigned long CFTypeID, CFOptionFlags;
typedef const void *CFTypeRef, *CFAllocatorRef, *CFPropertyListRef;
#define REF(name) typedef const struct __##name *name##Ref
REF(CFString); REF(CFData); REF(CFArray); REF(CFDictionary); REF(CFURL); REF(CTFont); REF(CTFontDescriptor); REF(CTFontCollection); REF(CGPath); REF(CFNumber); REF(CFDate);
#undef REF
typedef struct __CFArray *CFMutableArrayRef;
typedef struct __CFString *CFMutableStringRef;
typedef CFIndex CFStringNormalizationForm;
typedef struct __CFDictionary *CFMutableDictionaryRef;
typedef struct __CFError *CFErrorRef;
typedef struct { CFIndex location, length; } CFRange;
static inline CFRange CFRangeMake(CFIndex at, CFIndex n) { return (CFRange){at, n}; }
enum { kCFNotFound = -1 };
typedef CFIndex CFComparisonResult;
enum { kCFCompareLessThan = -1, kCFCompareEqualTo, kCFCompareGreaterThan };
enum { kCFCompareCaseInsensitive = 1, kCFCompareLocalized = 32 };
typedef uint32_t CFStringEncoding;
enum { kCFStringEncodingUTF8 = 0x08000100, kCFStringEncodingUTF16BE = 0x10000100 };
typedef CFComparisonResult (*CFComparatorFunction)(const void *, const void *, void *);
typedef struct { CFIndex version; const void *a, *b, *c, *d; } CFArrayCallBacks;
extern const CFArrayCallBacks kCFTypeArrayCallBacks;
typedef struct { CFIndex version; const void *a, *b, *c, *d, *e; } CFDictionaryKeyCallBacks;
typedef struct { CFIndex version; const void *a, *b, *c, *d; } CFDictionaryValueCallBacks;
extern const CFDictionaryKeyCallBacks kCFTypeDictionaryKeyCallBacks;
extern const CFDictionaryValueCallBacks kCFTypeDictionaryValueCallBacks;
extern const CFAllocatorRef kCFAllocatorNull;
extern const double kCFAbsoluteTimeIntervalSince1970;
typedef CFIndex CFNumberType;
enum { kCFNumberSInt32Type = 3, kCFNumberSInt64Type = 4 };
#define CFSTR(s) ((CFStringRef)__builtin___CFStringMakeConstantString(s))

void CFRelease(CFTypeRef);
Boolean CFEqual(CFTypeRef, CFTypeRef);
CFTypeRef CFRetain(CFTypeRef);
CFMutableArrayRef CFArrayCreateMutable(CFAllocatorRef, CFIndex, const CFArrayCallBacks *);
void CFArrayAppendValue(CFMutableArrayRef, const void *);
void CFArraySortValues(CFMutableArrayRef, CFRange, CFComparatorFunction, void *);
CFIndex CFArrayGetCount(CFArrayRef);
const void *CFArrayGetValueAtIndex(CFArrayRef, CFIndex);
CFArrayRef CFArrayCreate(CFAllocatorRef, const void **, CFIndex, const CFArrayCallBacks *);
CFDictionaryRef CFDictionaryCreate(CFAllocatorRef, const void **, const void **, CFIndex, const CFDictionaryKeyCallBacks *, const CFDictionaryValueCallBacks *);
CFMutableDictionaryRef CFDictionaryCreateMutable(CFAllocatorRef, CFIndex, const CFDictionaryKeyCallBacks *, const CFDictionaryValueCallBacks *);
void CFDictionarySetValue(CFMutableDictionaryRef, const void *, const void *);
const void *CFDictionaryGetValue(CFDictionaryRef, const void *);
CFNumberRef CFNumberCreate(CFAllocatorRef, CFNumberType, const void *);
Boolean CFNumberGetValue(CFNumberRef, CFNumberType, void *);
CFDateRef CFDateCreate(CFAllocatorRef, double);
CFIndex CFErrorGetCode(CFErrorRef);
CFDataRef CFDataCreateWithBytesNoCopy(CFAllocatorRef, const UInt8 *, CFIndex, CFAllocatorRef);
CFDataRef CFDataCreate(CFAllocatorRef, const UInt8 *, CFIndex);
const UInt8 *CFDataGetBytePtr(CFDataRef);
CFIndex CFDataGetLength(CFDataRef);
CFMutableStringRef CFStringCreateMutable(CFAllocatorRef, CFIndex most);
void CFStringAppendCharacters(CFMutableStringRef, const UniChar *, CFIndex);
void CFStringNormalize(CFMutableStringRef, CFStringNormalizationForm);
CFComparisonResult CFStringCompare(CFStringRef, CFStringRef, CFOptionFlags);
CFStringRef CFStringCreateCopy(CFAllocatorRef, CFStringRef);
CFStringRef CFStringCreateWithBytes(CFAllocatorRef, const UInt8 *, CFIndex, CFStringEncoding, Boolean);
CFStringRef CFStringCreateWithCString(CFAllocatorRef, const char *, CFStringEncoding);
CFStringRef CFStringCreateWithCharacters(CFAllocatorRef, const UniChar *, CFIndex);
CFStringRef CFStringCreateWithSubstring(CFAllocatorRef, CFStringRef, CFRange);
CFRange CFStringFind(CFStringRef, CFStringRef, CFOptionFlags);
UniChar CFStringGetCharacterAtIndex(CFStringRef, CFIndex);
void CFStringGetCharacters(CFStringRef, CFRange, UniChar *);
Boolean CFStringGetCString(CFStringRef, char *, CFIndex, CFStringEncoding);
CFIndex CFStringGetLength(CFStringRef);
Boolean CFStringHasPrefix(CFStringRef, CFStringRef);
CFURLRef CFURLCreateFromFileSystemRepresentation(CFAllocatorRef, const UInt8 *, CFIndex, Boolean);
Boolean CFURLGetFileSystemRepresentation(CFURLRef, Boolean, UInt8 *, CFIndex);
typedef struct __CFNotificationCenter *CFNotificationCenterRef;
typedef CFStringRef CFNotificationName;
typedef void (*CFNotificationCallback)(CFNotificationCenterRef, void *, CFNotificationName, const void *, CFDictionaryRef);
enum { CFNotificationSuspensionBehaviorDeliverImmediately = 4 };
CFNotificationCenterRef CFNotificationCenterGetLocalCenter(void);
void CFNotificationCenterAddObserver(CFNotificationCenterRef, const void *, CFNotificationCallback, CFStringRef, const void *, CFIndex);
void CFNotificationCenterPostNotification(CFNotificationCenterRef, CFNotificationName, const void *, CFDictionaryRef, Boolean);
typedef int32_t SInt32;
typedef const struct __CFBoolean *CFBooleanRef;
extern const CFBooleanRef kCFBooleanTrue, kCFBooleanFalse;
CFTypeID CFGetTypeID(CFTypeRef);
CFTypeID CFArrayGetTypeID(void);
CFTypeID CFDictionaryGetTypeID(void);
CFIndex CFDictionaryGetCount(CFDictionaryRef);
Boolean CFDictionaryContainsKey(CFDictionaryRef, const void *);
Boolean CFArrayContainsValue(CFArrayRef, CFRange, const void *);
#ifdef __cplusplus
}
#endif
