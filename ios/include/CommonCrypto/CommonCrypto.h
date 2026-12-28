// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What Mast uses of Apple's CommonCrypto besides its digests, declared after Apple's documentation.

#include_next <CommonCrypto/CommonDigest.h>
#include <stddef.h>
#include <stdint.h>

typedef int32_t CCCryptorStatus;
typedef uint32_t CCOperation, CCAlgorithm, CCOptions, CCPBKDFAlgorithm, CCPseudoRandomAlgorithm;
typedef struct _CCCryptor *CCCryptorRef;
enum { kCCEncrypt = 0, kCCAlgorithmAES = 0, kCCOptionECBMode = 2, kCCPBKDF2 = 2 };
enum { kCCPRFHmacAlgSHA1 = 1, kCCPRFHmacAlgSHA256 = 3, kCCPRFHmacAlgSHA384 = 4, kCCPRFHmacAlgSHA512 = 5 };
CCCryptorStatus CCCryptorCreate(CCOperation, CCAlgorithm, CCOptions, const void *key, size_t, const void *iv, CCCryptorRef *);
CCCryptorStatus CCCryptorUpdate(CCCryptorRef, const void *, size_t, void *, size_t room, size_t *moved);
CCCryptorStatus CCCryptorRelease(CCCryptorRef);
int CCKeyDerivationPBKDF(CCPBKDFAlgorithm, const char *password, size_t, const uint8_t *salt, size_t, CCPseudoRandomAlgorithm, unsigned rounds, uint8_t *to, size_t);
typedef enum { kCCHmacAlgSHA1, kCCHmacAlgMD5, kCCHmacAlgSHA256, kCCHmacAlgSHA384, kCCHmacAlgSHA512 } CCHmacAlgorithm;
typedef struct { uint32_t ctx[96]; } CCHmacContext;
void CCHmacInit(CCHmacContext *, CCHmacAlgorithm, const void *key, size_t);
void CCHmacUpdate(CCHmacContext *, const void *, size_t);
void CCHmacFinal(CCHmacContext *, void *to);
