// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// tests/ole/remote/worker.h: the interfaces that ps.cpp has proxies for and remote.cpp calls.
#pragma once
#define S STDMETHODCALLTYPE
struct IProgress : IUnknown {
    virtual HRESULT S Progress(long done, const wchar_t *what, long *go) = 0;
};
struct IWorker : IUnknown {
    virtual HRESULT S Add(long a, long b, long *sum) = 0;
    virtual HRESULT S Reals(double d, float f, long long big, short small, double *r) = 0;
    virtual HRESULT S Run(long n, IProgress *to, long *total) = 0;
    virtual HRESULT S Clone(IWorker **to) = 0;
    virtual HRESULT S Find(REFIID iid, void **to) = 0;
    virtual HRESULT S Text(const wchar_t *in, wchar_t **out) = 0;
    virtual HRESULT S Where(DWORD *process, DWORD *thread) = 0;
    virtual HRESULT S Fail(HRESULT r) = 0;
    virtual HRESULT S Die() = 0;
    virtual HRESULT S Swap(IProgress **both) = 0;
    virtual HRESULT S Read(unsigned char *to, ULONG room, ULONG *got) = 0;
    virtual HRESULT S Same(IUnknown *in, IUnknown **out) = 0;
};
// Its proxy goes on to IWorker's for the methods of that.
struct IMoreWorker : IWorker {
    virtual HRESULT S More(long *count) = 0;
};
// No DLL has proxies for this one.
struct IPrivate : IUnknown {
    virtual HRESULT S Nothing() = 0;
};
#undef S
static const IID IID_IProgress = {0x7A1D0C01, 0x52B4, 0x4E19, {0x8E, 0x11, 0x3B, 0x60, 0x0C, 0x5A, 0x77, 0x01}};
static const IID IID_IWorker = {0x7A1D0C02, 0x52B4, 0x4E19, {0x8E, 0x11, 0x3B, 0x60, 0x0C, 0x5A, 0x77, 0x01}};
static const IID IID_IMoreWorker = {0x7A1D0C03, 0x52B4, 0x4E19, {0x8E, 0x11, 0x3B, 0x60, 0x0C, 0x5A, 0x77, 0x01}};
static const IID IID_IPrivate = {0x7A1D0C04, 0x52B4, 0x4E19, {0x8E, 0x11, 0x3B, 0x60, 0x0C, 0x5A, 0x77, 0x01}};
static const CLSID CLSID_Proxies = {0x7A1D0C09, 0x52B4, 0x4E19, {0x8E, 0x11, 0x3B, 0x60, 0x0C, 0x5A, 0x77, 0x01}};
