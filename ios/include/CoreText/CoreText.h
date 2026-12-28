// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What host/draw.c and ios/drawing.c use of Core Text, declared after Apple's documentation.
#include <CoreGraphics/CoreGraphics.h>
typedef uint32_t CTFontSymbolicTraits, CTFontTableTag, CTFontOrientation, CTFontManagerScope, CTFontTableOptions;
enum { kCTFontItalicTrait = 1 << 0, kCTFontBoldTrait = 1 << 1, kCTFontMonoSpaceTrait = 1 << 10 };
enum { kCTFontOrientationHorizontal = 1, kCTFontManagerScopeProcess = 1, kCTFontTableOptionNoOptions = 0 };
enum { kCTFontTableHead = 'head', kCTFontTableHhea = 'hhea', kCTFontTableName = 'name', kCTFontTableOS2 = 'OS/2', kCTFontTablePost = 'post', kCTFontTableKern = 'kern' };
extern const CFStringRef kCTFontStyleNameKey, kCTFontURLAttribute, kCTFontFamilyNameAttribute, kCTFontDisplayNameAttribute;
CFTypeRef CTFontCopyAttribute(CTFontRef, CFStringRef);
CFArrayRef CTFontCopyAvailableTables(CTFontRef, CTFontTableOptions);
CFStringRef CTFontCopyFamilyName(CTFontRef);
CFStringRef CTFontCopyFullName(CTFontRef);
CFStringRef CTFontCopyName(CTFontRef, CFStringRef);
CFStringRef CTFontCopyPostScriptName(CTFontRef);
CFDataRef CTFontCopyTable(CTFontRef, CTFontTableTag, CTFontTableOptions);
CTFontRef CTFontCreateCopyWithAttributes(CTFontRef, CGFloat, const CGAffineTransform *, CTFontDescriptorRef);
CTFontRef CTFontCreateCopyWithSymbolicTraits(CTFontRef, CGFloat, const CGAffineTransform *, CTFontSymbolicTraits, CTFontSymbolicTraits);
CTFontRef CTFontCreateForString(CTFontRef, CFStringRef, CFRange);
CGPathRef CTFontCreatePathForGlyph(CTFontRef, CGGlyph, const CGAffineTransform *);
CTFontRef CTFontCreateWithFontDescriptor(CTFontDescriptorRef, CGFloat, const CGAffineTransform *);
CTFontRef CTFontCreateWithName(CFStringRef, CGFloat, const CGAffineTransform *);
void CTFontDrawGlyphs(CTFontRef, const CGGlyph *, const CGPoint *, size_t, CGContextRef);
double CTFontGetAdvancesForGlyphs(CTFontRef, CTFontOrientation, const CGGlyph *, CGSize *, CFIndex);
CGRect CTFontGetBoundingRectsForGlyphs(CTFontRef, CTFontOrientation, const CGGlyph *, CGRect *, CFIndex);
CGFloat CTFontGetAscent(CTFontRef);
CGFloat CTFontGetCapHeight(CTFontRef);
CGFloat CTFontGetDescent(CTFontRef);
CGFloat CTFontGetLeading(CTFontRef);
CGFloat CTFontGetSize(CTFontRef);
CGFloat CTFontGetXHeight(CTFontRef);
CFIndex CTFontGetGlyphCount(CTFontRef);
bool CTFontGetGlyphsForCharacters(CTFontRef, const UniChar *, CGGlyph *, CFIndex);
CGAffineTransform CTFontGetMatrix(CTFontRef);
CTFontSymbolicTraits CTFontGetSymbolicTraits(CTFontRef);
unsigned CTFontGetUnitsPerEm(CTFontRef);
CTFontCollectionRef CTFontCollectionCreateFromAvailableFonts(CFDictionaryRef);
CFArrayRef CTFontCollectionCreateMatchingFontDescriptors(CTFontCollectionRef);
CFTypeRef CTFontDescriptorCopyAttribute(CTFontDescriptorRef, CFStringRef);
CFArrayRef CTFontManagerCreateFontDescriptorsFromData(CFDataRef);
#ifdef __BLOCKS__
void CTFontManagerRegisterFontURLs(CFArrayRef, CTFontManagerScope, bool, bool (^)(CFArrayRef, bool));
#endif
bool CTFontManagerRegisterFontsForURL(CFURLRef, CTFontManagerScope, void *);
bool CTFontManagerUnregisterFontsForURL(CFURLRef, CTFontManagerScope, void *);
// The Mac has these two, and iOS doesn't: see ios/drawing.c.
#define CTFontManagerCopyAvailableFontFamilyNames mast_ios_font_families
#define CTFontManagerCopyAvailableFontURLs mast_ios_font_files
CFArrayRef mast_ios_font_families(void);
CFArrayRef mast_ios_font_files(void);
