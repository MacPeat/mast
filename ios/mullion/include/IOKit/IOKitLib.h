// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// The Mac's registry of devices, which an app on iOS has no way to: nothing is ever found in it.

#include <CoreFoundation/CoreFoundation.h>
#include <mach/mach.h>

typedef mach_port_t io_service_t, io_registry_entry_t, io_object_t;
enum { kIOMainPortDefault = 0 };
static inline CFDictionaryRef IORegistryEntryIDMatching(uint64_t id) { (void)id; return 0; }
static inline io_service_t IOServiceGetMatchingService(mach_port_t port, CFDictionaryRef matching) { (void)port; (void)matching; return 0; }
static inline CFTypeRef IORegistryEntryCreateCFProperty(io_registry_entry_t entry, CFStringRef key, CFAllocatorRef from, uint32_t options) {
    (void)entry; (void)key; (void)from; (void)options;
    return 0;
}
static inline kern_return_t IOObjectRelease(io_object_t object) { (void)object; return KERN_SUCCESS; }
