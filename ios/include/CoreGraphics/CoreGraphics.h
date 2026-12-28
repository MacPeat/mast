// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What host/ and ios/ use of Core Graphics, declared after Apple's documentation.
#include <CoreFoundation/CoreFoundation.h>

// The Mac's screens, which iOS doesn't have: ios/stubs.c says that there is none.
typedef uint32_t CGDirectDisplayID;
CGDirectDisplayID CGMainDisplayID(void);
size_t CGDisplayPixelsWide(CGDirectDisplayID), CGDisplayPixelsHigh(CGDirectDisplayID);

typedef double CGFloat;
typedef struct { CGFloat x, y; } CGPoint;
typedef struct { CGFloat width, height; } CGSize;
typedef struct { CGPoint origin; CGSize size; } CGRect;
typedef struct { CGFloat a, b, c, d, tx, ty; } CGAffineTransform;
extern const CGAffineTransform CGAffineTransformIdentity;
extern const CGRect CGRectZero;
static inline CGPoint CGPointMake(CGFloat x, CGFloat y) { return (CGPoint){x, y}; }
static inline CGRect CGRectMake(CGFloat x, CGFloat y, CGFloat w, CGFloat h) { return (CGRect){{x, y}, {w, h}}; }
static inline CGAffineTransform CGAffineTransformMake(CGFloat a, CGFloat b, CGFloat c, CGFloat d, CGFloat x, CGFloat y) { return (CGAffineTransform){a, b, c, d, x, y}; }
CGAffineTransform CGAffineTransformConcat(CGAffineTransform, CGAffineTransform);
CGAffineTransform CGAffineTransformInvert(CGAffineTransform);
CGAffineTransform CGAffineTransformMakeScale(CGFloat, CGFloat);
CGAffineTransform CGAffineTransformMakeTranslation(CGFloat, CGFloat);
CGRect CGRectApplyAffineTransform(CGRect, CGAffineTransform), CGRectInset(CGRect, CGFloat, CGFloat), CGRectUnion(CGRect, CGRect);
CGFloat CGRectGetMinX(CGRect), CGRectGetMinY(CGRect), CGRectGetMaxX(CGRect), CGRectGetMaxY(CGRect);
bool CGRectIsNull(CGRect);
CGPoint CGPointApplyAffineTransform(CGPoint, CGAffineTransform);

typedef struct CGColorSpace *CGColorSpaceRef;
typedef struct CGContext *CGContextRef;
typedef struct CGImage *CGImageRef;
typedef struct CGDataProvider *CGDataProviderRef;
typedef struct CGPath *CGMutablePathRef;
enum { kCGImageAlphaPremultipliedFirst = 2, kCGImageAlphaNoneSkipFirst = 6, kCGBitmapByteOrder32Little = 2 << 12 };
extern const CFStringRef kCGColorSpaceSRGB, kCGColorSpaceLinearSRGB, kCGColorSpaceExtendedLinearSRGB, kCGColorSpaceITUR_2020, kCGColorSpaceITUR_2100_PQ;
CGColorSpaceRef CGColorSpaceCreateDeviceRGB(void);
CGColorSpaceRef CGColorSpaceCreateWithName(CFStringRef);
CFDataRef CGColorSpaceCopyICCData(CGColorSpaceRef);
void CGColorSpaceRelease(CGColorSpaceRef);
CGContextRef CGBitmapContextCreate(void *, size_t, size_t, size_t, size_t, CGColorSpaceRef, uint32_t);
CGImageRef CGBitmapContextCreateImage(CGContextRef);
void CGContextClipToRect(CGContextRef, CGRect);
void CGContextClipToRects(CGContextRef, const CGRect *, size_t);
void CGContextConcatCTM(CGContextRef, CGAffineTransform);
void CGContextDrawImage(CGContextRef, CGRect, CGImageRef);
void CGContextFillRect(CGContextRef, CGRect);
void CGContextRelease(CGContextRef);
void CGContextScaleCTM(CGContextRef, CGFloat, CGFloat);
void CGContextTranslateCTM(CGContextRef, CGFloat, CGFloat);
void CGContextSetRGBFillColor(CGContextRef, CGFloat, CGFloat, CGFloat, CGFloat);
void CGContextSetShouldAntialias(CGContextRef, bool);
void CGContextSetShouldSmoothFonts(CGContextRef, bool);
void CGContextSetShouldSubpixelPositionFonts(CGContextRef, bool);
void CGContextSetShouldSubpixelQuantizeFonts(CGContextRef, bool);
void CGContextSetTextMatrix(CGContextRef, CGAffineTransform);
CGDataProviderRef CGDataProviderCreateWithCFData(CFDataRef);
void CGDataProviderRelease(CGDataProviderRef);
CGImageRef CGImageCreate(size_t, size_t, size_t, size_t, size_t, CGColorSpaceRef, uint32_t, CGDataProviderRef, const CGFloat *, bool, int32_t);
size_t CGImageGetHeight(CGImageRef);
size_t CGImageGetWidth(CGImageRef);
void CGImageRelease(CGImageRef);

typedef int32_t CGLineCap, CGLineJoin, CGPathElementType;
enum { kCGLineCapButt, kCGLineCapRound, kCGLineCapSquare };
enum { kCGLineJoinMiter, kCGLineJoinRound, kCGLineJoinBevel };
enum { kCGPathElementMoveToPoint, kCGPathElementAddLineToPoint, kCGPathElementAddQuadCurveToPoint, kCGPathElementAddCurveToPoint, kCGPathElementCloseSubpath };
typedef struct { CGPathElementType type; CGPoint *points; } CGPathElement;
typedef void (*CGPathApplierFunction)(void *, const CGPathElement *);
CGMutablePathRef CGPathCreateMutable(void);
CGPathRef CGPathCreateCopyByDashingPath(CGPathRef, const CGAffineTransform *, CGFloat, const CGFloat *, size_t);
CGPathRef CGPathCreateCopyByStrokingPath(CGPathRef, const CGAffineTransform *, CGFloat, CGLineCap, CGLineJoin, CGFloat);
void CGPathAddCurveToPoint(CGMutablePathRef, const CGAffineTransform *, CGFloat, CGFloat, CGFloat, CGFloat, CGFloat, CGFloat);
void CGPathAddLineToPoint(CGMutablePathRef, const CGAffineTransform *, CGFloat, CGFloat);
void CGPathMoveToPoint(CGMutablePathRef, const CGAffineTransform *, CGFloat, CGFloat);
void CGPathAddPath(CGMutablePathRef, const CGAffineTransform *, CGPathRef);
void CGPathAddRect(CGMutablePathRef, const CGAffineTransform *, CGRect);
void CGPathCloseSubpath(CGMutablePathRef);
void CGPathApply(CGPathRef, void *, CGPathApplierFunction);
void CGPathRelease(CGPathRef);
