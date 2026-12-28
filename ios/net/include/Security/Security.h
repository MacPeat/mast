// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What bridges/net uses of the Security framework, declared after Apple's documentation, so that it is built with no SDK.
#include <CoreFoundation/CoreFoundation.h>
#include <dispatch/dispatch.h>
#include <dlfcn.h>
#include <objc/NSObject.h>
#include <string.h>

typedef struct __SecCertificate *SecCertificateRef;
typedef struct __SecIdentity *SecIdentityRef;
typedef struct __SecKey *SecKeyRef;
typedef struct __SecPolicy *SecPolicyRef;
typedef struct __SecTrust *SecTrustRef;
enum {
    errSecSuccess = 0, errSecCreateChainFailed = -25318, errSecHostNameMismatch = -67602, errSecIncompleteCertRevocationCheck = -67635,
    errSecCertificateExpired = -67818, errSecCertificateNotValidYet = -67819, errSecCertificateRevoked = -67820, errSecNotTrusted = -67843,
    errSSLClosedAbort = -9806, errSSLPeerHandshakeFail = -9824, errSSLPeerBadCert = -9825, errSSLPeerUnsupportedCert = -9826, errSSLPeerCertUnknown = -9829, errSSLPeerAccessDenied = -9832,
};
enum { kSecRevocationUseAnyAvailableMethod = 3, kSecRevocationRequirePositiveResponse = 8 };

@protocol OS_sec_identity <NSObject> @end typedef NSObject<OS_sec_identity> *sec_identity_t;
@protocol OS_sec_trust <NSObject> @end typedef NSObject<OS_sec_trust> *sec_trust_t;
@protocol OS_sec_protocol_options <NSObject> @end typedef NSObject<OS_sec_protocol_options> *sec_protocol_options_t;
@protocol OS_sec_protocol_metadata <NSObject> @end typedef NSObject<OS_sec_protocol_metadata> *sec_protocol_metadata_t;
typedef enum : uint16_t { tls_protocol_version_TLSv10 = 0x0301, tls_protocol_version_TLSv12 = 0x0303, tls_protocol_version_TLSv13 = 0x0304 } tls_protocol_version_t;
typedef uint16_t tls_ciphersuite_t;
typedef void (^sec_protocol_verify_complete_t)(bool good);
typedef void (^sec_protocol_challenge_complete_t)(sec_identity_t identity);

#ifdef __cplusplus
extern "C" {
#endif
SecCertificateRef SecCertificateCreateWithData(CFAllocatorRef a, CFDataRef der);
CFDataRef SecCertificateCopyData(SecCertificateRef c);
int32_t SecCertificateCopyCommonName(SecCertificateRef c, CFStringRef *name);
SecPolicyRef SecPolicyCreateSSL(Boolean server, CFStringRef host);
SecPolicyRef SecPolicyCreateRevocation(CFOptionFlags flags);
int32_t SecTrustSetPolicies(SecTrustRef t, CFTypeRef policies);
int32_t SecTrustSetAnchorCertificates(SecTrustRef t, CFTypeRef certificates);
int32_t SecTrustSetAnchorCertificatesOnly(SecTrustRef t, unsigned char only);
bool SecTrustEvaluateWithError(SecTrustRef t, CFErrorRef *error);
CFArrayRef SecTrustCopyCertificateChain(SecTrustRef t);
CFDictionaryRef SecTrustCopyResult(SecTrustRef t);
int32_t SecTrustCreateWithCertificates(CFTypeRef certificates, CFTypeRef policies, SecTrustRef *t);
CFDataRef SecCertificateCopyNormalizedIssuerSequence(SecCertificateRef c);
CFDataRef SecCertificateCopyNormalizedSubjectSequence(SecCertificateRef c);
SecKeyRef SecCertificateCopyKey(SecCertificateRef c);
typedef CFStringRef SecKeyAlgorithm;
extern const SecKeyAlgorithm kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA1, kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA256,
    kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA384, kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA512,
    kSecKeyAlgorithmECDSASignatureMessageX962SHA256, kSecKeyAlgorithmECDSASignatureMessageX962SHA384, kSecKeyAlgorithmECDSASignatureMessageX962SHA512;
Boolean SecKeyVerifySignature(SecKeyRef key, SecKeyAlgorithm how, CFDataRef text, CFDataRef signature, CFErrorRef *error);

__attribute__((ns_returns_retained)) sec_identity_t sec_identity_create_with_certificates(SecIdentityRef i, CFArrayRef certificates);
SecTrustRef sec_trust_copy_ref(sec_trust_t t);
void sec_protocol_options_set_tls_server_name(sec_protocol_options_t o, const char *name);
void sec_protocol_options_add_tls_application_protocol(sec_protocol_options_t o, const char *name);
void sec_protocol_options_set_tls_resumption_enabled(sec_protocol_options_t o, bool on);
void sec_protocol_options_set_tls_tickets_enabled(sec_protocol_options_t o, bool on);
void sec_protocol_options_set_min_tls_protocol_version(sec_protocol_options_t o, tls_protocol_version_t v);
void sec_protocol_options_set_max_tls_protocol_version(sec_protocol_options_t o, tls_protocol_version_t v);
void sec_protocol_options_set_verify_block(sec_protocol_options_t o, void (^verify)(sec_protocol_metadata_t m, sec_trust_t t, sec_protocol_verify_complete_t done), dispatch_queue_t queue);
void sec_protocol_options_set_challenge_block(sec_protocol_options_t o, void (^challenge)(sec_protocol_metadata_t m, sec_protocol_challenge_complete_t done), dispatch_queue_t queue);
bool sec_protocol_metadata_access_distinguished_names(sec_protocol_metadata_t m, void (^each)(dispatch_data_t name));
const char *sec_protocol_metadata_get_negotiated_protocol(sec_protocol_metadata_t m);
tls_protocol_version_t sec_protocol_metadata_get_negotiated_tls_protocol_version(sec_protocol_metadata_t m);
tls_ciphersuite_t sec_protocol_metadata_get_negotiated_tls_ciphersuite(sec_protocol_metadata_t m);
#ifdef __cplusplus
}
#endif

// Newer than the oldest iOS that this runs on.
static inline const char *sec_protocol_metadata_copy_negotiated_protocol(sec_protocol_metadata_t m) {
    const char *name = sec_protocol_metadata_get_negotiated_protocol(m);
    return name ? strdup(name) : 0;
}
static inline CFDateRef mast_certificate_date(const char *function, SecCertificateRef c) {
    CFDateRef (*f)(SecCertificateRef) = (CFDateRef (*)(SecCertificateRef))dlsym(RTLD_DEFAULT, function);
    return f ? f(c) : 0;
}
#define SecCertificateCopyNotValidBeforeDate(c) mast_certificate_date("SecCertificateCopyNotValidBeforeDate", c)
#define SecCertificateCopyNotValidAfterDate(c) mast_certificate_date("SecCertificateCopyNotValidAfterDate", c)
// Only on the Mac: the fields of a certificate, and an identity of a certificate and a key that are in no keychain.
#define SecCertificateCopyValues(certificate, keys, error) ((void)(certificate), (void)(keys), (CFDictionaryRef)0)
#define kSecOIDX509V1SubjectName CFSTR("subject")
#define kSecOIDX509V1IssuerName CFSTR("issuer")
#define kSecOIDSubjectAltName CFSTR("2.5.29.17")
#define kSecPropertyKeyValue CFSTR("value")
#define SecIdentityCreate(allocator, certificate, key) ((void)(certificate), (void)(key), (SecIdentityRef)0)
