// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

// What bridges/net uses of CFNetwork.
#include <CoreFoundation/CoreFoundation.h>
#include <CoreFoundation/CFRunLoop.h>
typedef struct { CFIndex version; void *info; void *(*retain)(void *); void (*release)(void *); CFStringRef (*copyDescription)(void *); } CFStreamClientContext;
#ifdef __cplusplus
extern "C" {
#endif
typedef void (*CFProxyAutoConfigurationResultCallback)(void *client, CFArrayRef proxies, CFErrorRef error);
extern const CFStringRef kCFProxyTypeKey, kCFProxyHostNameKey, kCFProxyPortNumberKey, kCFProxyAutoConfigurationURLKey;
extern const CFStringRef kCFProxyTypeNone, kCFProxyTypeHTTP, kCFProxyTypeHTTPS, kCFProxyTypeSOCKS, kCFProxyTypeAutoConfigurationURL;
CFDictionaryRef CFNetworkCopySystemProxySettings(void);
CFArrayRef CFNetworkCopyProxiesForURL(CFURLRef url, CFDictionaryRef settings);
CFRunLoopSourceRef CFNetworkExecuteProxyAutoConfigurationURL(CFURLRef script, CFURLRef target, CFProxyAutoConfigurationResultCallback done, CFStreamClientContext *context);
#ifdef __cplusplus
}
#endif
