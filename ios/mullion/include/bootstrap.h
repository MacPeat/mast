// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// The server of names that a Mac's processes find each other's ports by. An app on iOS may not add to it.

#include <mach/mach.h>

typedef char name_t[128];
#define bootstrap_register2 mast_no_bootstrap_register2
#define bootstrap_look_up mast_no_bootstrap_look_up
#define bootstrap_check_in mast_no_bootstrap_check_in
kern_return_t bootstrap_look_up(mach_port_t, const name_t, mach_port_t *);
kern_return_t bootstrap_check_in(mach_port_t, const name_t, mach_port_t *);
