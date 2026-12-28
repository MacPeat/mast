// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// tests/ole/remote/ps.cpp: a DLL of proxies and stubs as MIDL would make it for worker.h: the tables of its interfaces, whose methods the
// interpreter calls and serves by their formats, written by hand as those of rpc.cpp.
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <objbase.h>
#include <rpc.h>
#include <rpcndr.h>
#include <initializer_list>
#include <vector>
#include "worker.h"

// The layouts of a DLL's tables.
typedef void (__RPC_STUB *Serve)(void *stub, void *channel, void *message, DWORD *phase);
struct ProxyHead { const void *info; const IID *iid; };
template <int N> struct ProxyTable { ProxyHead head; const void *methods[N]; };
struct StubTable { const IID *iid; const MIDL_SERVER_INFO *info; unsigned long count; const Serve *table; const void *methods[10]; };
struct ProxyFile { const void *const *proxies; const void *const *stubs; const char *const *names; const IID *const *bases; void *lookup; unsigned short size, version; const IID *const *others; LONG_PTR more[3]; };
struct Factory { const void *methods; LONG count; };
extern "C" {
HRESULT STDMETHODCALLTYPE IUnknown_QueryInterface_Proxy(IUnknown *, REFIID, void **);
ULONG STDMETHODCALLTYPE IUnknown_AddRef_Proxy(IUnknown *);
ULONG STDMETHODCALLTYPE IUnknown_Release_Proxy(IUnknown *);
HRESULT STDMETHODCALLTYPE CStdStubBuffer_QueryInterface(void *, REFIID, void **);
ULONG STDMETHODCALLTYPE CStdStubBuffer_AddRef(void *);
ULONG STDMETHODCALLTYPE NdrCStdStubBuffer_Release(void *, void *);
ULONG STDMETHODCALLTYPE NdrCStdStubBuffer2_Release(void *, void *);
HRESULT STDMETHODCALLTYPE CStdStubBuffer_Connect(void *, IUnknown *);
void STDMETHODCALLTYPE CStdStubBuffer_Disconnect(void *);
HRESULT STDMETHODCALLTYPE CStdStubBuffer_Invoke(void *, void *, void *);
void *STDMETHODCALLTYPE CStdStubBuffer_IsIIDSupported(void *, REFIID);
ULONG STDMETHODCALLTYPE CStdStubBuffer_CountRefs(void *);
HRESULT STDMETHODCALLTYPE CStdStubBuffer_DebugServerQueryInterface(void *, void **);
void STDMETHODCALLTYPE CStdStubBuffer_DebugServerRelease(void *, void *);
void __RPC_STUB NdrStubForwardingFunction(void *, void *, void *, DWORD *);
HRESULT RPC_ENTRY NdrDllGetClassObject(REFCLSID, REFIID, void **, const ProxyFile **, const CLSID *, Factory *);
HRESULT RPC_ENTRY NdrDllCanUnloadNow(Factory *);
HRESULT RPC_ENTRY NdrDllRegisterProxy(HMODULE, const ProxyFile **, const CLSID *);
HRESULT RPC_ENTRY NdrDllUnregisterProxy(HMODULE, const ProxyFile **, const CLSID *);
}

static Factory factory;
static ULONG STDMETHODCALLTYPE release(void *b) { return NdrCStdStubBuffer_Release(b, &factory); }
static ULONG STDMETHODCALLTYPE release2(void *b) { return NdrCStdStubBuffer2_Release(b, &factory); }
static void *__RPC_USER take(size_t n) { return CoTaskMemAlloc(n); }
static void __RPC_USER give(void *p) { CoTaskMemFree(p); }

typedef std::vector<unsigned char> Bytes;
static Bytes types, procs;
static void word(Bytes &f, unsigned v) { f.push_back((unsigned char)v); f.push_back((unsigned char)(v >> 8)); }
static int type(std::initializer_list<int> v) { int at = (int)types.size(); for (int x : v) types.push_back((unsigned char)x); return at; }
static void offset(int to) { word(types, (unsigned)(to - (int)types.size())); }
static int interface_of(const IID &iid) { int at = type({0x2F, 0x5A}); const unsigned char *p = (const unsigned char *)&iid; types.insert(types.end(), p, p + 16); return at; }
struct Parameter { int marks, size, type; };
static const int P = sizeof(void *);
/// A method: FC_AUTO_HANDLE, the flags of an object's by the second interpreter, and its arguments behind the object.
static unsigned short method(int number, std::initializer_list<Parameter> list) {
    unsigned short start = (unsigned short)procs.size();
    int at = P, stack = P;
    for (const Parameter &p : list) stack += P == 8 ? 8 : (p.size + 3) / 4 * 4;
    for (int x : {0x33, 0x6C, 0, 0, 0, 0}) procs.push_back((unsigned char)x);
    word(procs, number); word(procs, stack); word(procs, 0); word(procs, 8);
    procs.push_back(0x47); procs.push_back((unsigned char)list.size());
    for (int x : {P == 8 ? 10 : 8, 7, 0, 0, 0, 0, 0, 0}) procs.push_back((unsigned char)x);
    if (P == 8) word(procs, 0);
    for (const Parameter &p : list) { word(procs, p.marks); word(procs, at); word(procs, p.type); at += P == 8 ? 8 : (p.size + 3) / 4 * 4; }
    return start;
}
static MIDL_STUB_DESC stub;
static unsigned short progress_at[4], worker_at[15], more_at[16];
static MIDL_STUBLESS_PROXY_INFO progress_calls, worker_calls, more_calls;
static MIDL_SERVER_INFO progress_serves, worker_serves, more_serves;
static ProxyTable<4> progress_proxy; static ProxyTable<15> worker_proxy; static ProxyTable<16> more_proxy;
static StubTable progress_stub, worker_stub, more_stub;
static Serve more_table[16];
static const void *proxies[4], *stubs[4];
static const char *names[4] = {"IProgress", "IWorker", "IMoreWorker"};
static const IID *bases[4] = {NULL, NULL, &IID_IWorker};
static ProxyFile file;
static const ProxyFile *files[] = {&file, NULL};

static void fill(StubTable &t, const IID &iid, MIDL_SERVER_INFO &serves, MIDL_STUBLESS_PROXY_INFO &calls, unsigned short *at, int count, const Serve *table) {
    // The offsets are by the method's number.
    calls.pStubDesc = &stub; calls.ProcFormatString = procs.data(); calls.FormatStringOffset = at;
    serves.pStubDesc = &stub; serves.ProcString = procs.data(); serves.FmtStringOffset = at;
    t.iid = &iid; t.info = &serves; t.count = count; t.table = table;
    const void *m[] = {(void *)CStdStubBuffer_QueryInterface, (void *)CStdStubBuffer_AddRef, table ? (void *)release2 : (void *)release, (void *)CStdStubBuffer_Connect, (void *)CStdStubBuffer_Disconnect, (void *)CStdStubBuffer_Invoke,
        (void *)CStdStubBuffer_IsIIDSupported, (void *)CStdStubBuffer_CountRefs, (void *)CStdStubBuffer_DebugServerQueryInterface, (void *)CStdStubBuffer_DebugServerRelease};
    memcpy(t.methods, m, sizeof m);
}
template <int N> static void begin(ProxyTable<N> &t, const IID &iid, MIDL_STUBLESS_PROXY_INFO &calls) {
    t.head = {&calls, &iid};
    t.methods[0] = (void *)IUnknown_QueryInterface_Proxy; t.methods[1] = (void *)IUnknown_AddRef_Proxy; t.methods[2] = (void *)IUnknown_Release_Proxy;
}
static void describe() {
    type({0, 0});
    int text = type({0x12, 8, 0x25, 0x5C});                               // a unique text
    int texts = type({0x11, 0x14}); offset(text);                         // a ref to one
    int progress = interface_of(IID_IProgress), worker = interface_of(IID_IWorker), unknown = interface_of(IID_IUnknown);
    int progresses = type({0x11, 0x10}); offset(progress);
    int workers = type({0x11, 0x10}); offset(worker);
    int unknowns = type({0x11, 0x10}); offset(unknown);
    int bytes8 = type({0x1D, 0, 8, 0, 1, 0x5B});
    int guid = type({0x15, 3, 16, 0, 8, 6, 6, 0x4C, 0}); offset(bytes8); type({0x5B});
    int found = type({0x2F, 0x5C, 0x2B, 0, P, 0, 1, 0});                  // by the IID that the first argument leads to
    int finds = type({0x11, 0x10}); offset(found);
    int read = type({0x1C, 0, 1, 0, 0x29, 0, 2 * P, 0, 1, 0, 0x29, 0x54, 3 * P, 0, 1, 0, 1, 0x5B}); // as large as the second says, and so much of it as the third
    const int in = 0x48, out = 0x2150, back = 0x70;
    progress_at[3] = method(3, {{in, 4, 8}, {0xB, P, text}, {out, P, 8}, {back, 4, 8}});
    int i = 3;
    worker_at[i++] = method(3, {{in, 4, 8}, {in, 4, 8}, {out, P, 8}, {back, 4, 8}});
    worker_at[i++] = method(4, {{in, 8, 12}, {in, 4, 10}, {in, 8, 11}, {in, 4, 6}, {out, P, 12}, {back, 4, 8}});
    worker_at[i++] = method(5, {{in, 4, 8}, {0xB, P, progress}, {out, P, 8}, {back, 4, 8}});
    worker_at[i++] = method(6, {{0x13, P, workers}, {back, 4, 8}});
    worker_at[i++] = method(7, {{0x10B, P, guid}, {0x13, P, finds}, {back, 4, 8}});
    worker_at[i++] = method(8, {{0xB, P, text}, {0x13, P, texts}, {back, 4, 8}});
    worker_at[i++] = method(9, {{out, P, 9}, {out, P, 9}, {back, 4, 8}});
    worker_at[i++] = method(10, {{in, 4, 8}, {back, 4, 8}});
    worker_at[i++] = method(11, {{back, 4, 8}});
    worker_at[i++] = method(12, {{0x1B, P, progresses}, {back, 4, 8}});
    worker_at[i++] = method(13, {{0x113, P, read}, {in, 4, 9}, {out, P, 9}, {back, 4, 8}});
    worker_at[i++] = method(14, {{0xB, P, unknown}, {0x13, P, unknowns}, {back, 4, 8}});
    for (unsigned short &x : more_at) x = 0xFFFF;
    more_at[15] = method(15, {{out, P, 8}, {back, 4, 8}});
    stub.pfnAllocate = take; stub.pfnFree = give; stub.pFormatTypes = types.data(); stub.fCheckBounds = 1; stub.Version = 0x50002; stub.mFlags = 1;
    fill(progress_stub, IID_IProgress, progress_serves, progress_calls, progress_at, 4, NULL);
    fill(worker_stub, IID_IWorker, worker_serves, worker_calls, worker_at, 15, NULL);
    // The first methods are the base's.
    for (int k = 3; k < 15; k++) more_table[k] = NdrStubForwardingFunction;
    more_table[15] = (Serve)GetProcAddress(GetModuleHandleW(L"rpcrt4.dll"), "NdrStubCall2");
    fill(more_stub, IID_IMoreWorker, more_serves, more_calls, more_at, 16, more_table);
    begin(progress_proxy, IID_IProgress, progress_calls); begin(worker_proxy, IID_IWorker, worker_calls); begin(more_proxy, IID_IMoreWorker, more_calls);
    // The interpreter's are -1, or by name as in older DLLs, and the base's are 0.
    progress_proxy.methods[3] = (void *)-1;
    for (int k = 3; k < 15; k++) { char n[40]; wsprintfA(n, "ObjectStublessClient%d", k); worker_proxy.methods[k] = k % 2 ? (void *)-1 : (void *)GetProcAddress(GetModuleHandleW(L"rpcrt4.dll"), n); }
    more_proxy.methods[15] = (void *)-1;
    proxies[0] = &progress_proxy; proxies[1] = &worker_proxy; proxies[2] = &more_proxy;
    // A file's list of stubs leads to their heads, and that of the proxies to theirs.
    stubs[0] = &progress_stub; stubs[1] = &worker_stub; stubs[2] = &more_stub;
    file.proxies = proxies; file.stubs = stubs; file.names = names; file.bases = bases; file.size = 3; file.version = 2;
}
extern "C" BOOL WINAPI DllMain(HINSTANCE, DWORD why, void *) { if (why == DLL_PROCESS_ATTACH) describe(); return TRUE; }
extern "C" __declspec(dllexport) HRESULT WINAPI DllGetClassObject(REFCLSID c, REFIID iid, void **to) { return NdrDllGetClassObject(c, iid, to, files, &CLSID_Proxies, &factory); }
extern "C" __declspec(dllexport) HRESULT WINAPI DllCanUnloadNow() { return NdrDllCanUnloadNow(&factory); }
static HMODULE self() { HMODULE m = NULL; GetModuleHandleExW(6, (const wchar_t *)&factory, &m); return m; }
extern "C" __declspec(dllexport) HRESULT WINAPI DllRegisterServer() { return NdrDllRegisterProxy(self(), files, &CLSID_Proxies); }
extern "C" __declspec(dllexport) HRESULT WINAPI DllUnregisterServer() { return NdrDllUnregisterProxy(self(), files, &CLSID_Proxies); }
