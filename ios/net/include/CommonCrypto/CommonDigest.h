// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What bridges/net uses of CommonCrypto.
#include <stddef.h>
#include <stdint.h>
typedef uint32_t CC_LONG;
enum { CC_MD4_DIGEST_LENGTH = 16, CC_MD5_DIGEST_LENGTH = 16, CC_SHA1_DIGEST_LENGTH = 20, CC_SHA256_DIGEST_LENGTH = 32, CC_SHA384_DIGEST_LENGTH = 48, CC_SHA512_DIGEST_LENGTH = 64 };
#ifdef __cplusplus
extern "C" {
#endif
unsigned char *CC_MD4(const void *data, CC_LONG size, unsigned char *digest);
unsigned char *CC_MD5(const void *data, CC_LONG size, unsigned char *digest);
unsigned char *CC_SHA1(const void *data, CC_LONG size, unsigned char *digest);
unsigned char *CC_SHA256(const void *data, CC_LONG size, unsigned char *digest);
unsigned char *CC_SHA384(const void *data, CC_LONG size, unsigned char *digest);
unsigned char *CC_SHA512(const void *data, CC_LONG size, unsigned char *digest);
#ifdef __cplusplus
}
#endif
