// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// The Mac's windows and views, by which Mullion shows a picture without Mast. With Mast it asks the host, so these are
// here only for the source to compile: there are no windows and no screens (mac.m).

#import <Foundation/Foundation.h>
#import <QuartzCore/QuartzCore.h>

#define NSView MastNoView
#define NSWindow MastNoWindow
#define NSScreen MastNoScreen
#define NSApp ((MastNoWindow *)nil)
#define NSWindowDidChangeOcclusionStateNotification @"MastNoWindow"
#define NSWindowDidChangeScreenNotification @"MastNoWindowMoved"
#define NSWindowWillCloseNotification @"MastNoWindowClosed"
enum { NSWindowAbove = 1, NSWindowOcclusionStateVisible = 2 };
@class NSWindow;
@interface NSScreen : NSObject
@property (class, readonly) NSArray<NSScreen *> *screens;
@property (class, readonly) NSScreen *mainScreen;
@property (readonly, copy) NSDictionary *deviceDescription;
@property (readonly) NSRect frame;
@property (readonly) CGFloat backingScaleFactor, maximumExtendedDynamicRangeColorComponentValue, maximumPotentialExtendedDynamicRangeColorComponentValue,
    maximumReferenceExtendedDynamicRangeColorComponentValue;
@property (readonly) NSInteger maximumFramesPerSecond;
@property (readonly) NSTimeInterval minimumRefreshInterval, maximumRefreshInterval, displayUpdateGranularity, lastDisplayUpdateTimestamp;
@end
@interface NSView : NSObject
- (instancetype)initWithFrame:(NSRect)frame;
- (void)addSubview:(NSView *)view;
- (void)addSubview:(NSView *)view positioned:(NSInteger)where relativeTo:(NSView *)other;
- (void)removeFromSuperview;
- (NSView *)hitTest:(NSPoint)point;
@property BOOL wantsLayer, hidden;
@property (readonly, getter=isFlipped) BOOL flipped;
@property (retain) CALayer *layer;
@property NSRect frame;
@property (readonly) NSRect bounds;
@property (readonly) NSWindow *window;
@property (readonly) NSView *superview;
@end
@interface NSWindow : NSObject
@property (readonly) NSArray<NSWindow *> *windows;
@property (readonly) NSView *contentView;
@property (readonly) NSScreen *screen;
@property (readonly) NSUInteger occlusionState;
@property (readonly) NSInteger windowNumber;
- (NSRect)convertRectFromScreen:(NSRect)rect;
@end
