// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// tests/ole/remote.cpp: objects between processes: the running object table, marshalling, and the proxies and stubs of a DLL that only the program's
// manifest names, remote/ps.cpp's. The programs that it starts are itself, and in `other` itself for the other kind of processor.
#include "check.h"
#include "remote/worker.h"

static const wchar_t *BASE;                                                 // what this run's names begin with
static bool plain;                                                          // whether the program has no manifest
struct Local { Local(DWORD model = COINIT_MULTITHREADED) { OK(CoInitializeEx(NULL, model)); } ~Local() { CoUninitialize(); } };
static void pump(DWORD time, HANDLE until = NULL) {
    for (DWORD end = GetTickCount() + time;;) {
        DWORD now = GetTickCount(); if ((long)(end - now) <= 0) return;
        if (MsgWaitForMultipleObjects(until ? 1 : 0, &until, FALSE, end - now, QS_ALLINPUT) == WAIT_OBJECT_0 && until) return;
        for (MSG m; PeekMessageW(&m, NULL, 0, 0, PM_REMOVE);) DispatchMessageW(&m);
    }
}

template <class I> struct Object : I {
    LONG count = 1; const IID *iid;
    Object(const IID &i) : iid(&i) {}
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID i, void **to) override { *to = NULL; if (i != IID_IUnknown && !has(i)) return E_NOINTERFACE; *to = this; this->AddRef(); return S_OK; }
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&count); }
    ULONG STDMETHODCALLTYPE Release() override { LONG n = InterlockedDecrement(&count); if (!n) gone(); return n; }
    virtual bool has(REFIID i) { return i == *iid; }
    virtual void gone() {}
    virtual ~Object() {}
};
struct Teller : Object<IProgress> {
    DWORD thread = 0; long calls = 0, last = 0; std::wstring text; long stop = 1000000; IWorker *back = NULL;
    Teller() : Object(IID_IProgress) {}
    HRESULT STDMETHODCALLTYPE Progress(long done, const wchar_t *what, long *go) override {
        thread = GetCurrentThreadId(); calls++; last = done; text = what ? what : L"(null)"; *go = done < stop;
        // A call back into who calls.
        if (back) { long v = 0; if (back->Add(done, 1, &v) != S_OK || v != done + 1) *go = 0; }
        return S_OK;
    }
};
static HANDLE stopped; static LONG alive;
struct Worker : Object<IMoreWorker> {
    long made = 0;
    Worker() : Object(IID_IMoreWorker) { InterlockedIncrement(&alive); }
    bool has(REFIID i) override { return i == IID_IWorker || i == IID_IMoreWorker || i == IID_IPrivate; }
    void gone() override { if (InterlockedDecrement(&alive) == 0 && stopped) SetEvent(stopped); delete this; }
#define M HRESULT STDMETHODCALLTYPE
    M Add(long a, long b, long *sum) override { *sum = a + b; return S_OK; }
    M Reals(double d, float f, long long big, short small, double *r) override { *r = d * 2 + f * 4 + (double)(big >> 32) + small; return S_OK; }
    M Run(long n, IProgress *to, long *total) override {
        *total = 0; if (!to) return S_FALSE;
        for (long i = 0; i < n; i++) { long go = 7; HRESULT r = to->Progress(i, i % 2 ? L"odd" : NULL, &go); if (FAILED(r)) return r; *total += i; if (!go) return S_FALSE; }
        return S_OK;
    }
    M Clone(IWorker **to) override { *to = new Worker; made++; return S_OK; }
    M Find(REFIID iid, void **to) override { return QueryInterface(iid, to); }
    M Text(const wchar_t *in, wchar_t **out) override { *out = NULL; if (!in) return S_FALSE; *out = (wchar_t *)CoTaskMemAlloc(2 * wcslen(in) + 4); (*out)[0] = L'>'; wcscpy(*out + 1, in); return S_OK; }
    M Where(DWORD *process, DWORD *thread) override {
        *process = GetCurrentProcessId(); *thread = GetCurrentThreadId();
        // A call that is served has a client, and a context.
        DWORD level = 0; IServerSecurity *s = NULL; if (CoQueryClientBlanket(NULL, NULL, NULL, &level, NULL, NULL, NULL) != S_OK || level < RPC_C_AUTHN_LEVEL_CONNECT || CoGetCallContext(IID_IServerSecurity, (void **)&s) != S_OK || !s) return E_FAIL;
        s->Release(); return CoImpersonateClient() == S_OK && CoRevertToSelf() == S_OK ? S_OK : E_FAIL;
    }
    M Fail(HRESULT r) override { return r; }
    M Die() override { TerminateProcess(GetCurrentProcess(), 5); return S_OK; }
    M Swap(IProgress **both) override { Teller *mine = new Teller; if (!*both) return S_FALSE; long go; HRESULT r = (*both)->Progress(77, L"swap", &go); (*both)->Release(); *both = mine; return r; }
    M Read(unsigned char *to, ULONG room, ULONG *got) override { ULONG n = room > 5 ? room - 5 : room; for (ULONG i = 0; i < n; i++) to[i] = (unsigned char)(i * 7); *got = n; return n < room ? S_FALSE : S_OK; }
    M Same(IUnknown *in, IUnknown **out) override { *out = in; if (in) in->AddRef(); return S_OK; }
    M More(long *c) override { *c = 1234; return S_OK; }
#undef M
};

static IMoniker *item(const wchar_t *name) { std::wstring n = std::wstring(BASE) + name; IMoniker *m = NULL; OK(CreateItemMoniker(L"!", n.c_str(), &m)); return m; }
static HRESULT running(const wchar_t *name, IUnknown **to) {
    IRunningObjectTable *t = NULL; OK(GetRunningObjectTable(0, &t)); IMoniker *m = item(name); *to = (IUnknown *)1;
    HRESULT r = t->GetObject(m, to); IS(t->IsRunning(m), r == S_OK ? S_OK : S_FALSE); FILETIME f = {}; IS(t->GetTimeOfLastChange(m, &f), r == S_OK ? S_OK : MK_E_UNAVAILABLE); CHECK(r != S_OK || f.dwHighDateTime); m->Release(); t->Release(); return r;
}
static int listed(const wchar_t *name) {
    IRunningObjectTable *t = NULL; IEnumMoniker *e = NULL; IBindCtx *b = NULL; OK(CreateBindCtx(0, &b)); OK(GetRunningObjectTable(0, &t)); OK(t->EnumRunning(&e)); int n = 0; std::wstring want = std::wstring(L"!") + BASE + name;
    for (IMoniker *m; e && e->Next(1, &m, NULL) == S_OK; m->Release()) { wchar_t *w = NULL; if (SUCCEEDED(m->GetDisplayName(b, NULL, &w)) && w) { n += want == w; CoTaskMemFree(w); } }
    if (e) e->Release();
    b->Release(); t->Release(); return n;
}
static std::wstring here(const wchar_t *file) { wchar_t s[MAX_PATH]; GetModuleFileNameW(NULL, s, MAX_PATH); std::wstring w = s; return w.substr(0, w.rfind(L'\\') + 1) + file; }
static HANDLE event(const wchar_t *name) { return CreateEventW(NULL, TRUE, FALSE, (std::wstring(BASE) + name).c_str()); }
static PROCESS_INFORMATION child(const wchar_t *what, bool other = false) {
    std::wstring self = here(other ? L"other\\remote.exe" : plain ? L"plain.exe" : L"remote.exe"), line = L"\"" + self + L"\" " + what + L" " + BASE;
    STARTUPINFOW s = {}; s.cb = sizeof s; PROCESS_INFORMATION p = {}; CHECK(CreateProcessW(self.c_str(), &line[0], NULL, NULL, FALSE, 0, NULL, NULL, &s, &p)); return p;
}
static void done(PROCESS_INFORMATION &p, DWORD want) { DWORD code = 99; IS(WaitForSingleObject(p.hProcess, 30000), WAIT_OBJECT_0); GetExitCodeProcess(p.hProcess, &code); IS(code, want); CloseHandle(p.hProcess); CloseHandle(p.hThread); }

/// All that a worker of another process does, called from this one.
static void exercise(IUnknown *u, DWORD process, bool sta) {
    IWorker *w = NULL, *again = NULL; IMoreWorker *m = NULL; IUnknown *v = NULL; void *p = (void *)1;
    OK(u->QueryInterface(IID_IWorker, (void **)&w)); if (!w) return;
    OK(w->QueryInterface(IID_IUnknown, (void **)&v)); CHECK(v == u); if (v) v->Release();
    OK(u->QueryInterface(IID_IWorker, (void **)&again)); CHECK(again == w); if (again) again->Release();
    IS(u->QueryInterface(IID_IProgress, &p), E_NOINTERFACE); CHECK(!p);
    // The object has it, but nothing here has a proxy for it.
    p = (void *)1; IS(u->QueryInterface(IID_IPrivate, &p), E_NOINTERFACE); CHECK(!p);
    long n = 0; IS(w->Add(-5, 7, &n), S_OK); IS(n, 2); double d = 0; IS(w->Reals(2.5, 0.25f, 0x500000000ll, -3, &d), S_OK); CHECK(d == 8);
    IS(w->Fail(E_ACCESSDENIED), E_ACCESSDENIED); IS(w->Fail(S_FALSE), S_FALSE); IS(w->Fail(0x80041234), 0x80041234);
    DWORD where = 0, thread = 0, twice = 0; IS(w->Where(&where, &thread), S_OK); IS(where, process); IS(w->Where(&where, &twice), S_OK); CHECK(thread && twice); if (sta) IS(thread, twice);
    wchar_t *t = (wchar_t *)1; IS(w->Text(L"Bo", &t), S_OK); TEXT_IS(t, L">Bo"); CoTaskMemFree(t); t = (wchar_t *)1; IS(w->Text(NULL, &t), S_FALSE); CHECK(!t);
    std::wstring big(40000, L'x'); IS(w->Text(big.c_str(), &t), S_OK); CHECK(t && wcslen(t) == 40001); CoTaskMemFree(t);
    std::vector<unsigned char> b(20000, 0xEE); ULONG got = 0; IS(w->Read(b.data(), 20000, &got), S_FALSE); IS(got, 19995); CHECK(b[3] == 21 && b[19994] == (unsigned char)(19994 * 7) && b[19995] == 0xEE);
    IS(w->Add(1, 2, NULL), HRESULT_FROM_WIN32(RPC_X_NULL_REF_POINTER));
    // Calls back, on the thread of the apartment that waits, or on any of the multithreaded one.
    Teller g; long total = 0; IS(w->Run(5, &g, &total), S_OK); IS(total, 10); IS(g.calls, 5); IS(g.last, 4); CHECK(g.text == L"(null)");
    APTTYPE kind; APTTYPEQUALIFIER q; CoGetApartmentType(&kind, &q); if (kind == APTTYPE_STA || kind == APTTYPE_MAINSTA) IS(g.thread, GetCurrentThreadId());
    g.stop = 2; IS(w->Run(5, &g, &total), S_FALSE); IS(total, 3); IS(w->Run(5, NULL, &total), S_FALSE); g.stop = 1000; g.back = w; IS(w->Run(3, &g, &total), S_OK); IS(total, 3); g.back = NULL;
    // Its references of the other process go with the call.
    for (int i = 0; i < 200 && g.count != 1; i++) pump(10);
    IS(g.count, 1);
    IWorker *c = NULL; IS(w->Clone(&c), S_OK); CHECK(c && c != w); if (c) { IS(c->Add(1, 1, &n), S_OK); IS(n, 2); IS(c->Release(), 0); }
    IS(w->Find(IID_IMoreWorker, (void **)&m), S_OK); if (m) { IS(m->More(&n), S_OK); IS(n, 1234); IS(m->Add(30, 4, &n), S_OK); IS(n, 34); IWorker *x = NULL; IS(m->QueryInterface(IID_IWorker, (void **)&x), S_OK); CHECK(x == w); if (x) x->Release(); m->Release(); }
    p = (void *)1; IS(w->Find(IID_IProgress, &p), E_NOINTERFACE); CHECK(!p);
    Teller *mine = new Teller; IProgress *both = mine; IS(w->Swap(&both), S_OK); CHECK(both && both != mine); IS(mine->calls, 1); if (both) { long go = 0; IS(both->Progress(1, L"theirs", &go), S_OK); IS(go, 1); both->Release(); } IS(mine->count, 0);
    // An object that comes home is itself, and one that was the other's too.
    Teller h; IUnknown *o = NULL; IS(w->Same(&h, &o), S_OK); CHECK(o == &h); if (o) o->Release(); IS(w->Same(u, &o), S_OK); CHECK(o == u); if (o) o->Release(); IS(w->Same(NULL, &o), S_OK); CHECK(!o);
    // The blanket of a proxy.
    DWORD level = 0; OK(CoSetProxyBlanket(w, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE)); OK(CoQueryProxyBlanket(w, NULL, NULL, NULL, &level, NULL, NULL, NULL)); IS(level, RPC_C_AUTHN_LEVEL_CALL);
    w->Release();
}
static void with_server(const wchar_t *how, bool sta, bool other = false) {
    HANDLE ready = event(L"ready"), go = event(L"stop"), revoke = event(L"revoke"), revoked = event(L"revoked"); ResetEvent(ready); IUnknown *u = NULL; IS(running(L"worker", &u), MK_E_UNAVAILABLE); CHECK(!u);
    PROCESS_INFORMATION p = child(how, other); IS(WaitForSingleObject(ready, 30000), WAIT_OBJECT_0);
    IS(running(L"worker", &u), S_OK); IS(listed(L"worker"), 1); if (u && u != (IUnknown *)1) { exercise(u, p.dwProcessId, sta); }
    // One that is registered in both: this process's own is found first, and the second says so.
    Teller g; IRunningObjectTable *t = NULL; OK(GetRunningObjectTable(0, &t)); IMoniker *m = item(L"worker"); DWORD number = 0; IS(t->Register(ROTFLAGS_REGISTRATIONKEEPSALIVE, &g, m, &number), MK_S_MONIKERALREADYREGISTERED); IUnknown *v = NULL; IS(t->GetObject(m, &v), S_OK); CHECK(v == &g); if (v) v->Release(); IS(t->Revoke(number), S_OK); IS(g.count, 1); m->Release(); t->Release();
    SetEvent(revoke); IS(WaitForSingleObject(revoked, 30000), WAIT_OBJECT_0); v = NULL; IS(running(L"worker", &v), MK_E_UNAVAILABLE); IS(listed(L"worker"), 0);
    // What was taken before stays, and the server ends when it is let go.
    IWorker *w = NULL; if (u) { OK(u->QueryInterface(IID_IWorker, (void **)&w)); long n = 0; if (w) { IS(w->Add(2, 2, &n), S_OK); IS(n, 4); w->Release(); } IS(u->Release(), 0); }
    done(p, 0); for (HANDLE h : {ready, go, revoke, revoked}) { ResetEvent(h); CloseHandle(h); }
}
static void many() { Local l; with_server(L"serve", false); }
static void single() { Local l(COINIT_APARTMENTTHREADED); with_server(L"serve-single", true); with_server(L"serve", false); }
static void mixed() { Local l; with_server(L"serve-single", true); }
static void other_kind() { Local l(COINIT_APARTMENTTHREADED); with_server(L"serve-single", true, true); CoUninitialize(); OK(CoInitializeEx(NULL, COINIT_MULTITHREADED)); with_server(L"serve", false, true); }

static void dying() {
    Local l; HANDLE ready = event(L"ready"); PROCESS_INFORMATION p = child(L"serve"); IS(WaitForSingleObject(ready, 30000), WAIT_OBJECT_0);
    IUnknown *u = NULL; IWorker *w = NULL; IS(running(L"worker", &u), S_OK); if (u) OK(u->QueryInterface(IID_IWorker, (void **)&w)); long n;
    if (w) { HRESULT r = w->Die(); CHECK(r == HRESULT_FROM_WIN32(RPC_S_CALL_FAILED) || r == HRESULT_FROM_WIN32(RPC_S_SERVER_UNAVAILABLE)); r = w->Add(1, 1, &n); CHECK(r == HRESULT_FROM_WIN32(RPC_S_SERVER_UNAVAILABLE) || r == RPC_E_DISCONNECTED); CHECK(!CoIsHandlerConnected(w)); w->Release(); }
    if (u) IS(u->Release(), 0);
    done(p, 5); u = NULL; IS(running(L"worker", &u), MK_E_UNAVAILABLE); IS(listed(L"worker"), 0); ResetEvent(ready); CloseHandle(ready);
}
/// The other way: this process has the object, and a client ends without letting go.
static void client_dies() {
    Local l; HANDLE taken = event(L"taken"); stopped = NULL; Worker *w = new Worker; IRunningObjectTable *t = NULL; OK(GetRunningObjectTable(0, &t)); IMoniker *m = item(L"mine"); DWORD number = 0;
    // A weak entry has no reference of its own.
    IS(t->Register(0, static_cast<IWorker *>(w), m, &number), S_OK); IS(w->count, 1);
    PROCESS_INFORMATION p = child(L"take"); IS(WaitForSingleObject(taken, 30000), WAIT_OBJECT_0); CHECK(w->count > 1); done(p, 7);
    for (int i = 0; i < 300 && w->count != 1; i++) Sleep(10);
    IS(w->count, 1);
    // One that is disconnected.
    ResetEvent(taken); HANDLE cut = event(L"cut"); p = child(L"lose"); IS(WaitForSingleObject(taken, 30000), WAIT_OBJECT_0); OK(CoDisconnectObject(static_cast<IWorker *>(w), 0)); IS(w->count, 1); SetEvent(cut); done(p, 0);
    IS(t->Revoke(number), S_OK); IS(w->Release(), 0); m->Release(); t->Release(); CloseHandle(taken); CloseHandle(cut);
}
static int take(bool lose) {
    CoInitializeEx(NULL, COINIT_MULTITHREADED); IUnknown *u = NULL; IWorker *w = NULL; long n = 0; if (running(L"mine", &u) != S_OK || u->QueryInterface(IID_IWorker, (void **)&w) != S_OK || w->Add(1, 2, &n) != S_OK || n != 3) return 1;
    SetEvent(event(L"taken")); if (!lose) { Sleep(100); TerminateProcess(GetCurrentProcess(), 7); }
    WaitForSingleObject(event(L"cut"), 30000); return w->Add(1, 2, &n) == RPC_E_DISCONNECTED && failures == 0 ? 0 : 2;
}
static DWORD cookie; static IRunningObjectTable *table;
static int serve(bool sta) {
    CoInitializeEx(NULL, sta ? COINIT_APARTMENTTHREADED : COINIT_MULTITHREADED); stopped = event(L"none left"); ResetEvent(stopped); HANDLE revoke = event(L"revoke"); ResetEvent(revoke); Worker *w = new Worker; IMoniker *m = item(L"worker"); GetRunningObjectTable(0, &table);
    if (table->Register(ROTFLAGS_REGISTRATIONKEEPSALIVE, static_cast<IWorker *>(w), m, &cookie) != S_OK) return 2;
    w->Release(); m->Release(); SetEvent(event(L"ready"));
    if (sta) pump(60000, revoke); else WaitForSingleObject(revoke, 60000);
    if (table->Revoke(cookie) != S_OK) return 3;
    table->Release(); SetEvent(event(L"revoked")); if (sta) pump(20000, stopped); else WaitForSingleObject(stopped, 20000);
    // An answer may still be on its way.
    if (sta) pump(100); else Sleep(100);
    LONG left = alive; CoUninitialize(); return left ? 4 : 0;
}

/// Marshalling by hand: through bytes that another process reads, for one time, and as a table's.
static void references() {
    Local l; Teller g; IStream *s = NULL; OK(CreateStreamOnHGlobal(NULL, TRUE, &s)); LARGE_INTEGER zero = {};
    OK(CoMarshalInterface(s, IID_IProgress, &g, MSHCTX_LOCAL, NULL, MSHLFLAGS_NORMAL)); CHECK(g.count > 1);
    HGLOBAL h = NULL; OK(GetHGlobalFromStream(s, &h)); DWORD size = (DWORD)GlobalSize(h); DWORD *d = (DWORD *)GlobalLock(h); CHECK(size >= 68 && d[0] == 0x574F454D && d[1] == 1 && !memcmp(d + 2, &IID_IProgress, 16)); GlobalUnlock(h);
    s->Seek(zero, STREAM_SEEK_SET, NULL); OK(CoReleaseMarshalData(s)); IS(g.count, 1); s->Seek(zero, STREAM_SEEK_SET, NULL); void *p = NULL; CHECK(FAILED(CoUnmarshalInterface(s, IID_IProgress, &p))); CHECK(!p);
    s->Seek(zero, STREAM_SEEK_SET, NULL); OK(CoMarshalInterface(s, IID_IProgress, &g, MSHCTX_LOCAL, NULL, MSHLFLAGS_TABLESTRONG)); for (int i = 0; i < 2; i++) { s->Seek(zero, STREAM_SEEK_SET, NULL); p = NULL; OK(CoUnmarshalInterface(s, IID_IProgress, &p)); CHECK(p == &g); if (p) g.Release(); }
    s->Seek(zero, STREAM_SEEK_SET, NULL); OK(CoReleaseMarshalData(s)); IS(g.count, 1); s->Release();
}

// The DLL's proxy and stub by a channel of the program's own.
struct Message { void *binding; ULONG form; void *data; ULONG size, number; void *rest[8]; };
struct Loop : IUnknown {
    LONG count = 1; IUnknown *stub = NULL; long sent = 0; bool lost = false;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID i, void **to) override { bool good = i == IID_IUnknown || i.Data1 == 0xD5F56B60; *to = good ? this : NULL; if (good) AddRef(); return good ? S_OK : E_NOINTERFACE; }
    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&count); }
    ULONG STDMETHODCALLTYPE Release() override { return InterlockedDecrement(&count); }
    virtual HRESULT STDMETHODCALLTYPE GetBuffer(Message *m, REFIID) { m->data = CoTaskMemAlloc(m->size + 1); m->form = 0x10; return S_OK; }
    virtual HRESULT STDMETHODCALLTYPE SendReceive(Message *m, ULONG *status) {
        sent++; if (status) *status = 0; if (lost) { FreeBuffer(m); return RPC_E_SERVERFAULT; }
        void *before = m->data; HRESULT r = (*(HRESULT(STDMETHODCALLTYPE ***)(void *, Message *, void *))stub)[5](stub, m, this); if (m->data != before) CoTaskMemFree(before); return r;
    }
    virtual HRESULT STDMETHODCALLTYPE FreeBuffer(Message *m) { CoTaskMemFree(m->data); m->data = NULL; return S_OK; }
    virtual HRESULT STDMETHODCALLTYPE GetDestCtx(DWORD *c, void **d) { *c = MSHCTX_INPROC; if (d) *d = NULL; return S_OK; }
    virtual HRESULT STDMETHODCALLTYPE IsConnected() { return S_OK; }
};
struct ProxyBuffer : IUnknown { virtual HRESULT STDMETHODCALLTYPE Connect(void *) = 0; virtual void STDMETHODCALLTYPE Disconnect() = 0; };
struct PsFactory : IUnknown { virtual HRESULT STDMETHODCALLTYPE CreateProxy(IUnknown *, REFIID, ProxyBuffer **, void **) = 0; virtual HRESULT STDMETHODCALLTYPE CreateStub(REFIID, IUnknown *, IUnknown **) = 0; };
static void tables() {
    Local l; CLSID c = {}; OK(CoGetPSClsid(IID_IWorker, &c)); CHECK(c == CLSID_Proxies); static const IID IID_Factory = {0xD5F569D0, 0x593B, 0x101A, {0xB5, 0x69, 0x08, 0x00, 0x2B, 0x2D, 0xBF, 0x7A}}; PsFactory *f = NULL;
    IS(CoGetPSClsid(IID_IPrivate, &c), REGDB_E_IIDNOTREG); OK(CoGetClassObject(CLSID_Proxies, CLSCTX_INPROC_SERVER, NULL, IID_Factory, (void **)&f)); if (!f) return;
    HMODULE dll = GetModuleHandleW(L"remote_ps.dll"); CHECK(dll); HRESULT(WINAPI *idle)() = (HRESULT(WINAPI *)())(void *)GetProcAddress(dll, "DllCanUnloadNow"); IS(idle(), S_FALSE);
    ProxyBuffer *b = NULL; IWorker *w = NULL; IUnknown *stub = NULL; Counted outer; IS(f->CreateProxy(&outer, IID_IPrivate, &b, (void **)&w), E_NOINTERFACE); OK(f->CreateProxy(&outer, IID_IMoreWorker, &b, (void **)&w)); IS(outer.count, 2);
    Worker *o = new Worker; OK(f->CreateStub(IID_IMoreWorker, static_cast<IWorker *>(o), &stub)); Loop loop; loop.stub = stub; long n = 0;
    IS(((IMoreWorker *)w)->More(&n), CO_E_OBJNOTCONNECTED); OK(b->Connect(&loop)); IS(((IMoreWorker *)w)->More(&n), S_OK); IS(n, 1234); IS(w->Add(20, 3, &n), S_OK); IS(n, 23); IS(loop.sent, 2); wchar_t *t = NULL; IS(w->Text(L"in", &t), S_OK); TEXT_IS(t, L">in"); CoTaskMemFree(t);
    Teller g; IS(w->Run(3, &g, &n), S_OK); IS(g.calls, 3); IS(g.count, 1); loop.lost = true; IS(w->Run(3, &g, &n), RPC_E_SERVERFAULT); IS(n, 0); IS(g.count, 1); b->Disconnect(); IS(loop.count, 1); IS(w->Release(), 1); IS(b->Release(), 0);
    IS(stub->Release(), 0); IS(o->count, 1); o->Release(); f->Release(); IS(idle(), S_OK);
}
/// As a program that has no manifest: what the DLL writes into the registry.
static void registered() {
    HMODULE m = LoadLibraryW(here(L"remote_ps.dll").c_str()); CHECK(m); if (!m) return;
    HRESULT(WINAPI *in)() = (HRESULT(WINAPI *)())(void *)GetProcAddress(m, "DllRegisterServer"), (WINAPI *out)() = (HRESULT(WINAPI *)())(void *)GetProcAddress(m, "DllUnregisterServer");
    { CLSID c; IS(CoGetPSClsid(IID_IWorker, &c), REGDB_E_IIDNOTREG); IS(in(), S_OK); IS(CoGetPSClsid(IID_IWorker, &c), S_OK); CHECK(c == CLSID_Proxies); Local l; with_server(L"serve", false); IS(out(), S_OK); IS(CoGetPSClsid(IID_IWorker, &c), REGDB_E_IIDNOTREG); }
}
static void without_manifest() { PROCESS_INFORMATION p; plain = true; p = child(L"registered"); plain = false; done(p, 0); }

static const Test tests[] = { { "references", references }, { "tables", tables }, { "many", many }, { "single", single }, { "mixed", mixed }, { "dying", dying }, { "client_dies", client_dies }, { "without_manifest", without_manifest }, { "other_kind", other_kind } };
int main(int n, char **v) {
    setvbuf(stdout, NULL, _IONBF, 0);
    static wchar_t base[80]; swprintf(base, 80, L"mast remote %lu ", GetCurrentProcessId()); BASE = base;
    if (n > 2) { std::string s; for (int i = 2; i < n; i++) s += std::string(v[i]) + " "; swprintf(base, 80, L"%hs", s.c_str()); }
    if (n > 2 && !strncmp(v[1], "serve", 5)) return serve(!strcmp(v[1], "serve-single"));
    if (n > 2 && (!strcmp(v[1], "take") || !strcmp(v[1], "lose"))) return take(!strcmp(v[1], "lose"));
    if (n > 2 && !strcmp(v[1], "registered")) { plain = true; swprintf(base, 80, L"mast remote %lu ", GetCurrentProcessId()); registered(); return failures; }
    return run_all(tests, sizeof tests / sizeof *tests, n, v);
}
