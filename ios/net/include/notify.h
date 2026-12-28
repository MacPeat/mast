// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

#include <dispatch/dispatch.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
uint32_t notify_register_dispatch(const char *name, int *token, dispatch_queue_t queue, void (^handler)(int token));
uint32_t notify_cancel(int token);
#ifdef __cplusplus
}
#endif
