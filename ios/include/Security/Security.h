// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What Mast uses of Apple's Security, declared after Apple's documentation.

#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif
typedef int32_t OSStatus;
typedef struct __SecCertificate *SecCertificateRef;
typedef struct __SecKey *SecKeyRef;
typedef struct __SecPolicy *SecPolicyRef;
typedef struct __SecTrust *SecTrustRef;
typedef CFStringRef SecKeyAlgorithm;
enum { errSecNotAvailable = -25291, errSecCertificateRevoked = -67820, errSecNotTrusted = -67843 };

SecCertificateRef SecCertificateCreateWithData(CFAllocatorRef, CFDataRef);
CFDataRef SecCertificateCopyData(SecCertificateRef);
SecKeyRef SecCertificateCopyKey(SecCertificateRef);
CFDataRef SecCertificateCopyNormalizedIssuerSequence(SecCertificateRef);
CFDataRef SecCertificateCopyNormalizedSubjectSequence(SecCertificateRef);

enum { kSecRevocationUseAnyAvailableMethod = 3, kSecRevocationRequirePositiveResponse = 8 };
extern const CFStringRef kSecPolicyAppleCodeSigning;
SecPolicyRef SecPolicyCreateBasicX509(void);
SecPolicyRef SecPolicyCreateSSL(Boolean, CFStringRef);
SecPolicyRef SecPolicyCreateRevocation(CFOptionFlags);
SecPolicyRef SecPolicyCreateWithProperties(CFTypeRef, CFDictionaryRef);

OSStatus SecTrustCreateWithCertificates(CFTypeRef, CFTypeRef, SecTrustRef *);
CFArrayRef SecTrustCopyCertificateChain(SecTrustRef);
bool SecTrustEvaluateWithError(SecTrustRef, CFErrorRef *);
OSStatus SecTrustSetAnchorCertificates(SecTrustRef, CFArrayRef);
OSStatus SecTrustSetAnchorCertificatesOnly(SecTrustRef, Boolean);
OSStatus SecTrustSetNetworkFetchAllowed(SecTrustRef, Boolean);
OSStatus SecTrustSetVerifyDate(SecTrustRef, CFDateRef);
CFDictionaryRef SecTrustCopyResult(SecTrustRef);
// The Mac's alone: iOS doesn't tell an app which roots there are, nor what the person set for one.
typedef enum { kSecTrustSettingsDomainUser, kSecTrustSettingsDomainAdmin } SecTrustSettingsDomain;
enum { kSecTrustSettingsResultTrustRoot = 1, kSecTrustSettingsResultTrustAsRoot, kSecTrustSettingsResultDeny };
#define kSecTrustSettingsResult CFSTR("kSecTrustSettingsResult")
static inline OSStatus SecTrustSettingsCopyTrustSettings(SecCertificateRef c, SecTrustSettingsDomain of, CFArrayRef *to) { return errSecNotAvailable; }
static inline OSStatus SecTrustSettingsCopyCertificates(SecTrustSettingsDomain of, CFArrayRef *to) { return errSecNotAvailable; }
static inline OSStatus SecTrustCopyAnchorCertificates(CFArrayRef *to) { return errSecNotAvailable; }

extern const CFStringRef kSecAttrIsPermanent, kSecUseDataProtectionKeychain, kSecAttrKeyType, kSecAttrKeyTypeRSA, kSecAttrKeyTypeECSECPrimeRandom, kSecAttrKeyClass, kSecAttrKeyClassPublic, kSecAttrKeyClassPrivate, kSecAttrKeySizeInBits;
extern const SecKeyAlgorithm kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA1, kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA256,
    kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA384, kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA512,
    kSecKeyAlgorithmRSASignatureDigestPKCS1v15Raw, kSecKeyAlgorithmRSASignatureDigestPKCS1v15SHA1, kSecKeyAlgorithmRSASignatureDigestPKCS1v15SHA256,
    kSecKeyAlgorithmRSASignatureDigestPKCS1v15SHA384, kSecKeyAlgorithmRSASignatureDigestPKCS1v15SHA512,
    kSecKeyAlgorithmRSASignatureDigestPSSSHA1, kSecKeyAlgorithmRSASignatureDigestPSSSHA256, kSecKeyAlgorithmRSASignatureDigestPSSSHA384, kSecKeyAlgorithmRSASignatureDigestPSSSHA512,
    kSecKeyAlgorithmECDSASignatureMessageX962SHA256, kSecKeyAlgorithmECDSASignatureMessageX962SHA384, kSecKeyAlgorithmECDSASignatureMessageX962SHA512,
    kSecKeyAlgorithmECDSASignatureDigestX962, kSecKeyAlgorithmECDSASignatureDigestRFC4754,
    kSecKeyAlgorithmRSAEncryptionRaw, kSecKeyAlgorithmRSAEncryptionPKCS1, kSecKeyAlgorithmRSAEncryptionOAEPSHA1, kSecKeyAlgorithmRSAEncryptionOAEPSHA256,
    kSecKeyAlgorithmRSAEncryptionOAEPSHA384, kSecKeyAlgorithmRSAEncryptionOAEPSHA512, kSecKeyAlgorithmECDHKeyExchangeStandard;
SecKeyRef SecKeyCreateWithData(CFDataRef, CFDictionaryRef, CFErrorRef *);
SecKeyRef SecKeyCreateRandomKey(CFDictionaryRef, CFErrorRef *);
SecKeyRef SecKeyCopyPublicKey(SecKeyRef);
CFDataRef SecKeyCopyExternalRepresentation(SecKeyRef, CFErrorRef *);
CFDataRef SecKeyCreateSignature(SecKeyRef, SecKeyAlgorithm, CFDataRef, CFErrorRef *);
Boolean SecKeyVerifySignature(SecKeyRef, SecKeyAlgorithm, CFDataRef, CFDataRef, CFErrorRef *);
CFDataRef SecKeyCreateEncryptedData(SecKeyRef, SecKeyAlgorithm, CFDataRef, CFErrorRef *);
CFDataRef SecKeyCreateDecryptedData(SecKeyRef, SecKeyAlgorithm, CFDataRef, CFErrorRef *);
CFDataRef SecKeyCopyKeyExchangeResult(SecKeyRef, SecKeyAlgorithm, SecKeyRef, CFDictionaryRef, CFErrorRef *);
#ifdef __cplusplus
}
#endif
