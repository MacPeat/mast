// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once
// What Mast calls of the kernel's functions for memory. iOS's system library has them, and Apple's header for iOS doesn't.
#include <mach/mach.h>

kern_return_t mach_vm_deallocate(vm_map_t task, mach_vm_address_t at, mach_vm_size_t size);
kern_return_t mach_vm_region(vm_map_t task, mach_vm_address_t *at, mach_vm_size_t *size, vm_region_flavor_t kind, vm_region_info_t to,
                             mach_msg_type_number_t *count, mach_port_t *object);
kern_return_t mach_vm_region_recurse(vm_map_t task, mach_vm_address_t *at, mach_vm_size_t *size, natural_t *depth, vm_region_recurse_info_t to,
                                     mach_msg_type_number_t *count);
kern_return_t mach_vm_remap(vm_map_t task, mach_vm_address_t *at, mach_vm_size_t size, mach_vm_offset_t mask, int flags, vm_map_t from,
                            mach_vm_address_t what, boolean_t copy, vm_prot_t *now, vm_prot_t *most, vm_inherit_t inheritance);
kern_return_t mach_vm_read_overwrite(vm_map_read_t task, mach_vm_address_t at, mach_vm_size_t size, mach_vm_address_t to, mach_vm_size_t *done);
// Of the Mac's alone: ios/stubs.c has it.
kern_return_t thread_set_x86_64_compat(uint32_t on);
