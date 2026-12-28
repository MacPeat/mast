// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

#import <CoreGraphics/CoreGraphics.h>
#import <Foundation/Foundation.h>

@interface CALayer : NSObject
@property CGRect frame, bounds;
@property CGFloat contentsScale;
@property BOOL opaque, hidden;
@property BOOL wantsExtendedDynamicRangeContent;
@property (assign) id delegate;
@property (copy) NSString *contentsGravity;
- (void)addSublayer:(CALayer *)layer;
- (void)removeFromSuperlayer;
- (CALayer *)superlayer;
- (NSArray<CALayer *> *)sublayers;
@end
@interface CATransaction : NSObject
+ (void)begin;
+ (void)commit;
+ (void)flush;
+ (void)setDisableActions:(BOOL)off;
@end
__BEGIN_DECLS
CFTimeInterval CACurrentMediaTime(void);
__END_DECLS
