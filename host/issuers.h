// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// The certificates that a chain lacks between a server's and its root: they are fetched from where the certificates say that their issuers
// are, RFC 5280, 4.2.2.1, as Windows does for servers that forget to send them. Whether one of a chain was revoked. And what both need, the
// reading of DER and of an http address.
// For host/secure.c, and for bridges/net/wire.mm, which has it in a namespace of its own and in C++.
#pragma once
#include <Security/Security.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <poll.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <time.h>
#include <unistd.h>

typedef struct { uint32_t tag; const uint8_t *at, *end, *start; } der;   // `end` is also where the next one begins
static int next(const uint8_t *p, const uint8_t *end, der *d) {
    if (end - p < 2) return 0;
    d->start = p;
    d->tag = *p++;
    size_t n = *p++;
    if (n & 0x80) {
        int k = n & 0x7F;
        if (k == 0 || k > 4 || end - p < k) return 0;
        for (n = 0; k; k--) n = n << 8 | *p++;
    }
    if ((size_t)(end - p) < n) return 0;
    d->at = p;
    d->end = p + n;
    return 1;
}
static int is(der d, const char *oid, size_t n) { return d.tag == 6 && (size_t)(d.end - d.at) == n && !memcmp(d.at, oid, n); }
// The parts of a certificate that this needs: its number, and its extensions.
static int parts(const uint8_t *p, const uint8_t *end, der *number, der *extensions) {
    der d, e;
    if (!next(p, end, &d) || !next(d.at, d.end, &d) || !next(d.at, d.end, number)) return 0;
    if (number->tag == 0xA0 && !next(number->end, d.end, number)) return 0;
    extensions->tag = 0;
    for (p = number->end; next(p, d.end, &e); p = e.end) if (e.tag == 0xA3) return next(e.at, e.end, extensions);
    return 1;
}
// The value of an extension of a list of them.
static int extension(der list, const char *oid, size_t n, der *value) {
    der e, name;
    if (!list.tag) return 0;
    for (const uint8_t *p = list.at; next(p, list.end, &e); p = e.end) {
        if (!next(e.at, e.end, &name) || !is(name, oid, n)) continue;
        if (!next(name.end, e.end, value)) return 0;
        if (value->tag == 1 && !next(value->end, e.end, value)) return 0;
        return next(value->at, value->end, value);
    }
    return 0;
}
static int64_t now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000 + t.tv_nsec / 1000000; }
static int ready(int fd, short what, int64_t until) {
    struct pollfd p = { fd, what, 0 };
    int64_t left = until - now();
    int r;
    while ((r = left > 0 ? poll(&p, 1, (int)left) : 0) < 0 && errno == EINTR) left = until - now();
    return r > 0;
}
// The body that an address gives, at most 32 MB within 10 seconds, or NULL. No other address is followed.
static uint8_t *fetch(const char *address, size_t *size) {
    char host[256], ask[2048];
    // The address is a stranger's, and a line's end in it would begin a request of the stranger's own.
    for (const char *c = address; *c; c++) if (*c <= ' ' || *c > '~') return NULL;
    const char *path = strchr(address + 7, '/'), *port = "80";
    size_t n = path ? (size_t)(path - address - 7) : strlen(address + 7);
    if (!n || n >= sizeof host) return NULL;
    memcpy(host, address + 7, n);
    host[n] = 0;
    int m = snprintf(ask, sizeof ask, "GET %s HTTP/1.0\r\nHost: %s\r\nAccept: */*\r\nConnection: close\r\n\r\n", path ? path : "/", host);
    if (m <= 0 || m >= (int)sizeof ask) return NULL;
    char *colon = strchr(host, ':');
    if (colon) { *colon = 0; port = colon + 1; }
    struct addrinfo want, *list;
    memset(&want, 0, sizeof want);
    want.ai_socktype = SOCK_STREAM;
    want.ai_flags = AI_ADDRCONFIG;
    if (getaddrinfo(host, port, &want, &list)) return NULL;
    int64_t until = now() + 10000;
    int fd = -1;
    for (struct addrinfo *a = list; a && fd < 0; a = a->ai_next) {
        fd = socket(a->ai_family, a->ai_socktype, a->ai_protocol);
        if (fd < 0) continue;
        int yes = 1, bad = 0;
        socklen_t k = sizeof bad;
        setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &yes, sizeof yes);
        fcntl(fd, F_SETFL, O_NONBLOCK);
        fcntl(fd, F_SETFD, FD_CLOEXEC);
        if (connect(fd, a->ai_addr, a->ai_addrlen) && (errno != EINPROGRESS || !ready(fd, POLLOUT, a->ai_next ? now() + 3000 : until)
            || getsockopt(fd, SOL_SOCKET, SO_ERROR, &bad, &k) || bad)) { close(fd); fd = -1; }
    }
    freeaddrinfo(list);
    if (fd < 0) return NULL;
    uint8_t *b = NULL;
    size_t have = 0, room = 0;
    int good = ready(fd, POLLOUT, until) && write(fd, ask, (size_t)m) == m;
    while (good) {
        if (have == room) {
            uint8_t *more = room >= 32u << 20 ? NULL : (uint8_t *)realloc(b, room = room ? 2 * room : 65536);
            if (!more) { good = 0; break; }
            b = more;
        }
        ssize_t r = read(fd, b + have, room - have);
        if (r == 0) break;
        if (r > 0) have += (size_t)r;
        else if (errno != EINTR && (errno != EAGAIN || !ready(fd, POLLIN, until))) good = 0;
    }
    close(fd);
    uint8_t *body = good && have > 16 && !memcmp(b, "HTTP/1.", 7) && !memcmp(b + 8, " 200", 4) ? (uint8_t *)memmem(b, have, "\r\n\r\n", 4) : NULL;
    if (!body) { free(b); return NULL; }
    *size = have - (size_t)(body + 4 - b);
    memmove(b, body + 4, *size);
    return b;
}
// What was fetched, lists and certificates.
static struct fetched { char *address; uint8_t *body; size_t size; } kept[16];
static unsigned turn;
static pthread_mutex_t lists = PTHREAD_MUTEX_INITIALIZER;
static void keep(const char *address, uint8_t *body, size_t size) {
    pthread_mutex_lock(&lists);
    unsigned i = turn++ % 16;
    free(kept[i].address);
    free(kept[i].body);
    kept[i].address = strdup(address);
    kept[i].body = body;
    kept[i].size = size;
    pthread_mutex_unlock(&lists);
}
static int is_issuer(SecCertificateRef above, SecCertificateRef c) {
    CFDataRef a = SecCertificateCopyNormalizedSubjectSequence(above), b = SecCertificateCopyNormalizedIssuerSequence(c);
    int r = a && b && CFEqual(a, b);
    if (a) CFRelease(a);
    if (b) CFRelease(b);
    return r;
}
// What such a place gives: a certificate, or a "certs-only" message of RFC 5652, the .p7c files, with the issuer of `c` among them.
static SecCertificateRef certificate_in(CFDataRef d, SecCertificateRef c) {
    SecCertificateRef r = SecCertificateCreateWithData(NULL, d);
    if (r) return r;
    der all, kind, part, one;
    const uint8_t *p = CFDataGetBytePtr(d);
    if (!next(p, p + CFDataGetLength(d), &all) || !next(all.at, all.end, &kind) || !is(kind, "\x2A\x86\x48\x86\xF7\x0D\x01\x07\x02", 9)
        || !next(kind.end, all.end, &part) || part.tag != 0xA0 || !next(part.at, part.end, &all) || !next(all.at, all.end, &part)) return NULL;
    // Its version, the hashes and the content come before the certificates.
    for (int i = 0; i < 3; i++) if (!next(part.end, all.end, &part)) return NULL;
    if (part.tag != 0xA0) return NULL;
    for (p = part.at; !r && next(p, part.end, &one); p = one.end) {
        CFDataRef each = CFDataCreate(NULL, one.start, one.end - one.start);
        r = SecCertificateCreateWithData(NULL, each);
        CFRelease(each);
        if (r && !is_issuer(r, c)) { CFRelease(r); r = NULL; }
    }
    return r;
}
// The certificate of the one that issued another, from the place that authorityInfoAccess names, or NULL.
static SecCertificateRef issuer_of(SecCertificateRef c) {
    char address[1024];
    der number, extensions, places, one, name, uri;
    CFDataRef d = SecCertificateCopyData(c), found = NULL;
    const uint8_t *p = CFDataGetBytePtr(d);
    *address = 0;
    if (parts(p, p + CFDataGetLength(d), &number, &extensions) && extension(extensions, "\x2B\x06\x01\x05\x05\x07\x01\x01", 8, &places))
        for (p = places.at; !*address && next(p, places.end, &one); p = one.end) {
            if (!next(one.at, one.end, &name) || !is(name, "\x2B\x06\x01\x05\x05\x07\x30\x02", 8) || !next(name.end, one.end, &uri)) continue;
            size_t n = (size_t)(uri.end - uri.at);
            if (uri.tag == 0x86 && n > 7 && n < sizeof address && !memcmp(uri.at, "http://", 7)) { memcpy(address, uri.at, n); address[n] = 0; }
        }
    CFRelease(d);
    if (!*address) return NULL;
    pthread_mutex_lock(&lists);
    for (int i = 0; i < 16 && !found; i++) if (kept[i].address && !strcmp(kept[i].address, address)) found = CFDataCreate(NULL, kept[i].body, (CFIndex)kept[i].size);
    pthread_mutex_unlock(&lists);
    uint8_t *body = NULL;
    size_t size;
    if (!found && (body = fetch(address, &size))) found = CFDataCreate(NULL, body, (CFIndex)size);
    SecCertificateRef r = found ? certificate_in(found, c) : NULL;
    if (r && body) keep(address, body, size); else free(body);
    if (found) CFRelease(found);
    return r;
}
// Fetches the issuers that a chain lacks at its end, which the Mac doesn't, and gives it a new trust with them. What they
// are worth is judged as if they had come along. `policy` is one or an array of them.
static void complete(SecTrustRef *trust, CFMutableArrayRef list, CFTypeRef policy) {
    for (int i = 0; i < 4; i++) {
        CFErrorRef why = NULL;
        bool good = SecTrustEvaluateWithError(*trust, &why);
        if (why) CFRelease(why);
        CFArrayRef chain = good ? NULL : SecTrustCopyCertificateChain(*trust);
        if (!chain) return;
        SecCertificateRef last = (SecCertificateRef)CFArrayGetValueAtIndex(chain, CFArrayGetCount(chain) - 1), above = NULL;
        if (!is_issuer(last, last)) above = issuer_of(last);
        CFRelease(chain);
        if (!above) return;
        CFArrayAppendValue(list, above);
        CFRelease(above);
        SecTrustRef t = NULL;
        if (SecTrustCreateWithCertificates(list, policy, &t)) return;
        CFRelease(*trust);
        *trust = t;
    }
}

// Revocation. The Mac asks with OCSP and has a list of its own, but many authorities have only the lists of RFC 5280
// now, whose places the certificates name. Those are fetched here by plain HTTP, as they are signed themselves.

// The first http address of the list's places: DistributionPoint, its name, fullName, a URI.
static int place(der points, char *to, size_t room) {
    der point, name, full, uri;
    for (const uint8_t *p = points.at; next(p, points.end, &point); p = point.end) {
        if (!next(point.at, point.end, &name) || name.tag != 0xA0 || !next(name.at, name.end, &full) || full.tag != 0xA0) continue;
        for (const uint8_t *q = full.at; next(q, full.end, &uri); q = uri.end) {
            size_t n = (size_t)(uri.end - uri.at);
            if (uri.tag == 0x86 && n > 7 && n < room && !memcmp(uri.at, "http://", 7)) { memcpy(to, uri.at, n); to[n] = 0; return 1; }
        }
    }
    return 0;
}
static SecKeyAlgorithm message(der oid) {
    static const struct { const char *oid; size_t n; const SecKeyAlgorithm *how; } known[] = {
        { "\x2A\x86\x48\x86\xF7\x0D\x01\x01\x05", 9, &kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA1 },
        { "\x2A\x86\x48\x86\xF7\x0D\x01\x01\x0B", 9, &kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA256 },
        { "\x2A\x86\x48\x86\xF7\x0D\x01\x01\x0C", 9, &kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA384 },
        { "\x2A\x86\x48\x86\xF7\x0D\x01\x01\x0D", 9, &kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA512 },
        { "\x2A\x86\x48\xCE\x3D\x04\x03\x02", 8, &kSecKeyAlgorithmECDSASignatureMessageX962SHA256 },
        { "\x2A\x86\x48\xCE\x3D\x04\x03\x03", 8, &kSecKeyAlgorithmECDSASignatureMessageX962SHA384 },
        { "\x2A\x86\x48\xCE\x3D\x04\x03\x04", 8, &kSecKeyAlgorithmECDSASignatureMessageX962SHA512 },
    };
    for (size_t i = 0; i < sizeof known / sizeof *known; i++) if (is(oid, known[i].oid, known[i].n)) return *known[i].how;
    return NULL;
}
static time_t when(der d) {
    struct tm t;
    memset(&t, 0, sizeof t);
    char s[20] = { 0 };
    size_t n = (size_t)(d.end - d.at);
    if (n < 13 || n > 15) return 0;
    memcpy(s, d.at, n);
    return strptime(s, d.tag == 0x18 ? "%Y%m%d%H%M%SZ" : "%y%m%d%H%M%SZ", &t) ? timegm(&t) : 0;
}
// What a list says of a certificate's number: 0 good, 1 revoked, 2 if the list doesn't count: another's, too old, not
// signed by `issuer`, or with a critical extension that this doesn't know.
static uint64_t listed(const uint8_t *p, size_t size, const char *address, SecKeyRef issuer, der number, int authority) {
    der whole, list, how, signature, d, revoked = { 0, NULL, NULL, NULL }, oid, e;
    if (!next(p, p + size, &whole) || !next(whole.at, whole.end, &list) || !next(list.end, whole.end, &how) || !next(how.at, how.end, &oid)
        || !next(how.end, whole.end, &signature) || signature.tag != 3 || signature.end - signature.at < 2) return 2;
    SecKeyAlgorithm algorithm = message(oid);
    if (!algorithm) return 2;
    CFDataRef text = CFDataCreateWithBytesNoCopy(NULL, list.start, list.end - list.start, kCFAllocatorNull);
    CFDataRef sign = CFDataCreateWithBytesNoCopy(NULL, signature.at + 1, signature.end - signature.at - 1, kCFAllocatorNull);
    int good = SecKeyVerifySignature(issuer, algorithm, text, sign, NULL);
    CFRelease(text);
    CFRelease(sign);
    if (!good || !next(list.at, list.end, &d)) return 2;
    if (d.tag == 2 && !next(d.end, list.end, &d)) return 2;                                   // the version, then the algorithm
    if (!next(d.end, list.end, &d) || !next(d.end, list.end, &d)) return 2;                   // the issuer, and when it was made
    if (!next(d.end, list.end, &d) || (d.tag != 0x17 && d.tag != 0x18) || when(d) < time(NULL)) return 2;
    const uint8_t *at = d.end;
    if (next(at, list.end, &d) && d.tag == 0x30) { revoked = d; at = d.end; }
    if (next(at, list.end, &d) && d.tag == 0xA0) {
        if (!next(d.at, d.end, &d)) return 2;
        for (at = d.at; next(at, d.end, &e); at = e.end) {
            der critical;
            if (!next(e.at, e.end, &oid) || !next(oid.end, e.end, &critical) || critical.tag != 1 || !*critical.at) continue;
            // issuingDistributionPoint: the list is a part: of one place, or only for authorities or for the others.
            der whom, f;
            if (!is(oid, "\x55\x1D\x1C", 3) || !next(critical.end, e.end, &whom) || !next(whom.at, whom.end, &whom)) return 2;
            for (const uint8_t *q = whom.at; next(q, whom.end, &f); q = f.end) {
                int yes = f.at < f.end && *f.at;
                if (f.tag == 0xA0 ? !memmem(f.at, (size_t)(f.end - f.at), address, strlen(address)) : f.tag == 0x81 ? yes && authority
                    : f.tag == 0x82 ? yes && !authority : f.tag != 0x84 || yes) return 2;
            }
        }
    }
    size_t n = (size_t)(number.end - number.at);
    if (revoked.tag) for (at = revoked.at; next(at, revoked.end, &e); at = e.end)
        if (next(e.at, e.end, &d) && (size_t)(d.end - d.at) == n && !memcmp(d.at, number.at, n)) return 1;
    return 0;
}
// Whether a certificate was revoked by its issuer: 0 no, 1 yes, 2 that can't be found out.
static uint64_t revoked(SecCertificateRef c, SecCertificateRef by) {
    char address[1024];
    der number, extensions, points;
    CFDataRef d = SecCertificateCopyData(c);
    const uint8_t *p = CFDataGetBytePtr(d);
    uint64_t r = 2;
    SecKeyRef issuer = SecCertificateCopyKey(by);
    if (issuer && parts(p, p + CFDataGetLength(d), &number, &extensions) && extension(extensions, "\x55\x1D\x1F", 3, &points) && place(points, address, sizeof address)) {
        // basicConstraints says whether the certificate is an authority's.
        der basic, flag;
        int authority = extension(extensions, "\x55\x1D\x13", 3, &basic) && next(basic.at, basic.end, &flag) && flag.tag == 1 && *flag.at;
        pthread_mutex_lock(&lists);
        for (int i = 0; i < 16 && r == 2; i++) if (kept[i].address && !strcmp(kept[i].address, address)) r = listed(kept[i].body, kept[i].size, address, issuer, number, authority);
        pthread_mutex_unlock(&lists);
        size_t size;
        uint8_t *body = r == 2 ? fetch(address, &size) : NULL;
        if (body) {
            r = listed(body, size, address, issuer, number, authority);
            keep(address, body, size);
        }
    }
    if (issuer) CFRelease(issuer);
    CFRelease(d);
    return r;
}
// Asks for the certificate `i` of a chain: the authority's list first, then the Mac. 3 if no one is above it.
static uint64_t asked(SecTrustRef trust, uint64_t i) {
    CFArrayRef chain = trust ? SecTrustCopyCertificateChain(trust) : NULL;
    if (!chain) return 2;
    uint64_t r = 3;
    if ((CFIndex)i + 1 < CFArrayGetCount(chain)) {
        SecCertificateRef c = (SecCertificateRef)CFArrayGetValueAtIndex(chain, (CFIndex)i), by = (SecCertificateRef)CFArrayGetValueAtIndex(chain, (CFIndex)i + 1);
        r = revoked(c, by);
        if (r == 2) {
            const void *two[2] = { c, by };
            CFArrayRef pair = CFArrayCreate(NULL, two, 2, &kCFTypeArrayCallBacks), top = CFArrayCreate(NULL, two + 1, 1, &kCFTypeArrayCallBacks);
            SecPolicyRef policy = SecPolicyCreateRevocation(kSecRevocationUseAnyAvailableMethod | kSecRevocationRequirePositiveResponse);
            SecTrustRef t = NULL;
            CFErrorRef why = NULL;
            if (!SecTrustCreateWithCertificates(pair, policy, &t)) {
                SecTrustSetAnchorCertificates(t, top);
                if (SecTrustEvaluateWithError(t, &why)) r = 0;
                else if (why && CFErrorGetCode(why) == errSecCertificateRevoked) r = 1;
            }
            if (why) CFRelease(why);
            if (t) CFRelease(t);
            CFRelease(policy);
            CFRelease(pair);
            CFRelease(top);
        }
    }
    CFRelease(chain);
    return r;
}
