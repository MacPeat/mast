// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only

// The roots that a program with a TLS of its own finds, as curl with OpenSSL does: how many ROOT has, how many when it is opened again,
// and a sum of all of them that doesn't depend on their order. Between the two one of them is let go of too often, which may not take it
// out of the store that all of the program shares. See run.sh for the ways it is started in.
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>

static int roots(unsigned long long *sum) {
    HCERTSTORE store = CertOpenSystemStoreA(0, "ROOT");
    PCCERT_CONTEXT c = NULL;
    int n = 0;
    *sum = 0;
    while (store && (c = CertEnumCertificatesInStore(store, c))) {
        unsigned long long h = 14695981039346656037ull;
        for (DWORD i = 0; i < c->cbCertEncoded; i++) h = (h ^ c->pbCertEncoded[i]) * 1099511628211ull;
        *sum += h, n++;
    }
    if (store) CertCloseStore(store, 0);
    return n;
}
int main(void) {
    unsigned long long sum;
    int first = roots(&sum);
    HCERTSTORE store = CertOpenSystemStoreA(0, "ROOT");
    PCCERT_CONTEXT c = NULL;
    for (int i = 0; i < 20 && first; i++) c = CertEnumCertificatesInStore(store, c);
    for (int i = 0; i < 3 && c; i++) CertFreeCertificateContext(c);
    CertCloseStore(store, 0);
    int again = roots(&sum);
    printf("%d %d %llx\n", first, again, sum);
    return 0;
}
