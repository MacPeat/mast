// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// What Mullion takes from macOS and iOS has not, or has otherwise: windows and screens of AppKit's (there are none, as
// Mast's host has them), names of ports, the list of graphics devices, and the question which system this is.

#define MAST_MAC 1
#import <Cocoa/Cocoa.h>
#import <Metal/Metal.h>
#include <bootstrap.h>
#include <objc/message.h>
#include <objc/runtime.h>
#include <pthread.h>
#include <sys/sysctl.h>

@implementation NSScreen
@dynamic deviceDescription, frame, backingScaleFactor, maximumExtendedDynamicRangeColorComponentValue, maximumPotentialExtendedDynamicRangeColorComponentValue,
    maximumReferenceExtendedDynamicRangeColorComponentValue, maximumFramesPerSecond, minimumRefreshInterval, maximumRefreshInterval, displayUpdateGranularity,
    lastDisplayUpdateTimestamp;
+ (NSArray *)screens { return nil; }
+ (NSScreen *)mainScreen { return nil; }
@end
@implementation NSView
@dynamic wantsLayer, hidden, flipped, layer, frame, bounds, window, superview;
- (instancetype)initWithFrame:(NSRect)frame { (void)frame; [self release]; return nil; }
- (void)addSubview:(NSView *)view { (void)view; }
- (void)addSubview:(NSView *)view positioned:(NSInteger)where relativeTo:(NSView *)other { (void)view; (void)where; (void)other; }
- (void)removeFromSuperview {}
- (NSView *)hitTest:(NSPoint)point { (void)point; return nil; }
@end

kern_return_t bootstrap_register2(mach_port_t port, const name_t name, mach_port_t give, int flags) {
    (void)port; (void)name; (void)give; (void)flags;
    return KERN_NOT_SUPPORTED;
}
kern_return_t bootstrap_look_up(mach_port_t port, const name_t name, mach_port_t *found) {
    (void)port; (void)name;
    *found = MACH_PORT_NULL;
    return KERN_NOT_SUPPORTED;
}
kern_return_t bootstrap_check_in(mach_port_t port, const name_t name, mach_port_t *found) { return bootstrap_look_up(port, name, found); }

// A property of a device that this iOS has not says no, where the call would stop the program.
static NSUInteger says_no(id self, SEL name) { (void)self; (void)name; return 0; }
static void fill_in(Class device) {
    static const char *const names[] = {
        "supportsPlacementSparse", "isDepth24Stencil8PixelFormatSupported", "isLowPower", "isHeadless", "isRemovable", "location", "locationNumber",
        "maxTransferRate", "peerGroupID", "peerIndex", "peerCount", "supportsBCTextureCompression", "recommendedMaxWorkingSetSize",
        "supportsShaderBarycentricCoordinates", "areBarycentricCoordsSupported", "supportsPullModelInterpolation", "supportsQueryTextureLOD",
    };
    for (unsigned i = 0; i < sizeof names / sizeof *names; i++) {
        SEL name = sel_registerName(names[i]);
        if (!class_respondsToSelector(device, name)) class_addMethod(device, name, (IMP)says_no, "Q@:");
    }
}
static void nothing(id self, SEL name) { (void)self; (void)name; }
static NSUInteger says_yes(id self, SEL name) { (void)self; (void)name; return 1; }
static void fill(Class c, const char *text, IMP does, const char *types) {
    SEL name = sel_registerName(text);
    if (c && !class_respondsToSelector(c, name)) class_addMethod(c, name, does, types);
}
static id<MTLDevice> found;
static void find(void) {
    found = MTLCreateSystemDefaultDevice();
    if (!found) return;
    fill_in(object_getClass(found));
    fill(object_getClass(found), "setShouldMaximizeConcurrentCompilation:", (IMP)nothing, "v@:B");
    // iOS always waits for the display.
    fill(objc_lookUpClass("CAMetalLayer"), "displaySyncEnabled", (IMP)says_yes, "B@:");
    fill(objc_lookUpClass("CAMetalLayer"), "setDisplaySyncEnabled:", (IMP)nothing, "v@:B");
}
id<MTLDevice> mast_metal_device(void) {
    static pthread_once_t once = PTHREAD_ONCE_INIT;
    pthread_once(&once, find);
    return [found retain];
}
NSArray<id<MTLDevice>> *mast_metal_devices(void) {
    id<MTLDevice> device = mast_metal_device();
    NSArray *all = device ? [[NSArray alloc] initWithObjects:&device count:1] : [[NSArray alloc] init];
    [device release];
    return all;
}

// clang's @available asks this, from its own library, which a build without Apple's tools has not.
static struct { unsigned major, minor, patch; } release;
static void read_release(void) {
    char text[32] = "";
    size_t size = sizeof text - 1;
    if (sysctlbyname("kern.osproductversion", text, &size, NULL, 0) == 0) sscanf(text, "%u.%u.%u", &release.major, &release.minor, &release.patch);
}
int32_t __isPlatformVersionAtLeast(uint32_t platform, uint32_t major, uint32_t minor, uint32_t patch) {
    static pthread_once_t once = PTHREAD_ONCE_INIT;
    (void)platform;
    pthread_once(&once, read_release);
    if (release.major != major) return release.major > major;
    if (release.minor != minor) return release.minor > minor;
    return release.patch >= patch;
}
int32_t __isOSVersionAtLeast(int32_t major, int32_t minor, int32_t patch) { return __isPlatformVersionAtLeast(2, major, minor, patch); }
