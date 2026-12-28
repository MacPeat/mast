// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What bridges/input uses of Core Haptics, declared after Apple's documentation, so that building it needs no SDK.

#import <Foundation/Foundation.h>

typedef NSString *CHHapticEventParameterID, *CHHapticDynamicParameterID, *CHHapticEventType;
typedef NS_ENUM(NSInteger, CHHapticEngineStoppedReason) { CHHapticEngineStoppedReasonSystemError = -1 };
@interface CHHapticEventParameter : NSObject
- (instancetype)initWithParameterID:(CHHapticEventParameterID)parameter value:(float)value;
@end
@interface CHHapticDynamicParameter : NSObject
- (instancetype)initWithParameterID:(CHHapticDynamicParameterID)parameter value:(float)value relativeTime:(NSTimeInterval)time;
@end
@interface CHHapticEvent : NSObject
- (instancetype)initWithEventType:(CHHapticEventType)type parameters:(NSArray<CHHapticEventParameter *> *)parameters relativeTime:(NSTimeInterval)time duration:(NSTimeInterval)duration;
@end
@interface CHHapticPattern : NSObject
- (instancetype)initWithEvents:(NSArray<CHHapticEvent *> *)events parameters:(NSArray<CHHapticDynamicParameter *> *)parameters error:(NSError **)error;
@end
@protocol CHHapticAdvancedPatternPlayer <NSObject>
- (BOOL)startAtTime:(NSTimeInterval)time error:(NSError **)error;
- (BOOL)stopAtTime:(NSTimeInterval)time error:(NSError **)error;
- (BOOL)sendParameters:(NSArray<CHHapticDynamicParameter *> *)parameters atTime:(NSTimeInterval)time error:(NSError **)error;
@property BOOL loopEnabled;
@end
@interface CHHapticEngine : NSObject
@property BOOL playsHapticsOnly;
@property (copy) void (^resetHandler)(void);
@property (copy) void (^stoppedHandler)(CHHapticEngineStoppedReason);
- (BOOL)startAndReturnError:(NSError **)error;
- (id<CHHapticAdvancedPatternPlayer>)createAdvancedPlayerWithPattern:(CHHapticPattern *)pattern error:(NSError **)error;
@end
__BEGIN_DECLS
extern CHHapticEventParameterID const CHHapticEventParameterIDHapticIntensity, CHHapticEventParameterIDHapticSharpness;
extern CHHapticEventType const CHHapticEventTypeHapticContinuous;
extern CHHapticDynamicParameterID const CHHapticDynamicParameterIDHapticIntensityControl;
__END_DECLS
