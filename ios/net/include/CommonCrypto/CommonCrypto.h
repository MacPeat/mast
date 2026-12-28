// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

#include <CommonCrypto/CommonDigest.h>
enum { kCCEncrypt, kCCDecrypt };
enum { kCCAlgorithmRC4 = 4 };
enum { kCCHmacAlgSHA1, kCCHmacAlgMD5, kCCHmacAlgSHA256 };
#ifdef __cplusplus
extern "C" {
#endif
int32_t CCCrypt(uint32_t operation, uint32_t algorithm, uint32_t options, const void *key, size_t key_size, const void *start, const void *in, size_t in_size, void *out, size_t out_size, size_t *moved);
void CCHmac(uint32_t algorithm, const void *key, size_t key_size, const void *data, size_t size, void *mac);
#ifdef __cplusplus
}
#endif
