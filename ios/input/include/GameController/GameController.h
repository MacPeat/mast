// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What bridges/input and ios/input use of GameController, declared after Apple's documentation, so that building it needs
// no SDK.

#import <Foundation/Foundation.h>

@class GCController, GCExtendedGamepad, GCDeviceHaptics, CHHapticEngine;
typedef NS_ENUM(NSInteger, GCSystemGestureState) { GCSystemGestureStateEnabled = 0, GCSystemGestureStateAlwaysReceive = 1, GCSystemGestureStateDisabled = 2 };
typedef NS_ENUM(NSInteger, GCDeviceBatteryState) { GCDeviceBatteryStateUnknown = -1, GCDeviceBatteryStateDischarging, GCDeviceBatteryStateCharging, GCDeviceBatteryStateFull };
typedef NS_ENUM(NSInteger, GCControllerPlayerIndex) { GCControllerPlayerIndexUnset = -1, GCControllerPlayerIndex1, GCControllerPlayerIndex2, GCControllerPlayerIndex3, GCControllerPlayerIndex4 };
typedef NSString *GCHapticsLocality;

@interface GCControllerElement : NSObject
@property GCSystemGestureState preferredSystemGestureState;
@end
@interface GCControllerAxisInput : GCControllerElement
@property (readonly) float value;
@end
@interface GCControllerButtonInput : GCControllerElement
@property (readonly) float value;
@property (readonly, getter=isPressed) BOOL pressed;
@end
@interface GCControllerDirectionPad : GCControllerElement
@property (readonly) GCControllerAxisInput *xAxis, *yAxis;
@property (readonly) GCControllerButtonInput *up, *down, *left, *right;
@end
@interface GCPhysicalInputProfile : NSObject
@end
@interface GCExtendedGamepad : GCPhysicalInputProfile
@property (copy) void (^valueChangedHandler)(GCExtendedGamepad *gamepad, GCControllerElement *element);
@property (readonly) GCControllerDirectionPad *dpad, *leftThumbstick, *rightThumbstick;
@property (readonly) GCControllerButtonInput *buttonA, *buttonB, *buttonX, *buttonY, *buttonMenu, *buttonOptions, *buttonHome,
    *leftThumbstickButton, *rightThumbstickButton, *leftShoulder, *rightShoulder, *leftTrigger, *rightTrigger;
@end
@interface GCXboxGamepad : GCExtendedGamepad
@end
@interface GCDualShockGamepad : GCExtendedGamepad
@end
@interface GCDualSenseGamepad : GCExtendedGamepad
@end
@interface GCDeviceBattery : NSObject
@property (readonly) float batteryLevel;
@property (readonly) GCDeviceBatteryState batteryState;
@end
@interface GCDeviceHaptics : NSObject
@property (readonly) NSSet<GCHapticsLocality> *supportedLocalities;
- (CHHapticEngine *)createEngineWithLocality:(GCHapticsLocality)locality;
@end
@interface GCController : NSObject
// The Mac's alone. It is asked about HID devices, of which there are none here.
+ (BOOL)supportsHIDDevice:(struct __IOHIDDevice *)device;
@property (class, readonly) NSArray<GCController *> *controllers;
@property (class) BOOL shouldMonitorBackgroundEvents;
@property (retain) dispatch_queue_t handlerQueue;
@property (readonly, copy) NSString *vendorName, *productCategory;
@property GCControllerPlayerIndex playerIndex;
@property (readonly) GCDeviceBattery *battery;
@property (readonly) GCDeviceHaptics *haptics;
@property (readonly) GCExtendedGamepad *extendedGamepad;
@end

// A controller on the screen, which the system draws and which is one of the controllers above.
@interface GCVirtualControllerConfiguration : NSObject
@property (retain) NSSet<NSString *> *elements;
@property BOOL hidden;
@end
@interface GCVirtualController : NSObject
- (instancetype)initWithConfiguration:(GCVirtualControllerConfiguration *)configuration;
- (void)connectWithReplyHandler:(void (^)(NSError *error))handler;
- (void)disconnect;
- (void)setValue:(CGFloat)value forButtonElement:(NSString *)element;
- (void)setPosition:(CGPoint)position forDirectionPadElement:(NSString *)element;
@property (readonly) GCController *controller;
@end

__BEGIN_DECLS
extern NSString *const GCControllerDidConnectNotification, *const GCControllerDidDisconnectNotification;
extern GCHapticsLocality const GCHapticsLocalityDefault, GCHapticsLocalityLeftHandle, GCHapticsLocalityRightHandle;
extern NSString *const GCInputButtonA, *const GCInputButtonB, *const GCInputButtonX, *const GCInputButtonY, *const GCInputLeftShoulder,
    *const GCInputRightShoulder, *const GCInputLeftTrigger, *const GCInputRightTrigger, *const GCInputLeftThumbstick, *const GCInputRightThumbstick,
    *const GCInputDirectionPad, *const GCInputButtonMenu, *const GCInputButtonOptions;
__END_DECLS
