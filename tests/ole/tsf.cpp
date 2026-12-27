// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// tests/ole/tsf.cpp: text services, with no text service or window of the program's own.
#include "check.h"
#include <msctf.h>

typedef HRESULT (WINAPI *Manager)(ITfThreadMgr **);
static Manager get_manager, create_manager;

static DWORD WINAPI other_thread(void *first) {
    ITfThreadMgr *p = NULL;
    IS(get_manager(&p), E_FAIL); CHECK(!p);
    IS(create_manager(&p), S_OK); CHECK(p && p != first);
    if (p) p->Release();
    return 0;
}

static void managers() {
    HMODULE m = LoadLibraryW(L"msctf.dll");
    get_manager = (Manager)(void *)GetProcAddress(m, "TF_GetThreadMgr");
    create_manager = (Manager)(void *)GetProcAddress(m, "TF_CreateThreadMgr");
    CHECK(get_manager && create_manager);
    if (!get_manager || !create_manager) return;

    ITfThreadMgr *p = (ITfThreadMgr *)1;
    IS(get_manager(&p), E_FAIL); CHECK(!p);
    IS(CoInitialize(NULL), S_OK);
    ITfThreadMgrEx *ex = NULL;
    IS(CoCreateInstance(CLSID_TF_ThreadMgr, NULL, CLSCTX_INPROC_SERVER, IID_ITfThreadMgrEx, (void **)&ex), S_OK);
    if (!ex) { CoUninitialize(); return; }
    ITfThreadMgr *base = NULL;
    IS(ex->QueryInterface(IID_ITfThreadMgr, (void **)&base), S_OK);
    IS(get_manager(&p), S_OK); CHECK(p == base); if (p) p->Release();
    IS(create_manager(&p), S_OK); CHECK(p == base); if (p) p->Release();
    HANDLE t = CreateThread(NULL, 0, other_thread, base, 0, NULL);
    IS(WaitForSingleObject(t, INFINITE), WAIT_OBJECT_0); CloseHandle(t);

    DWORD flags = 1;
    IS(ex->GetActiveFlags(&flags), S_OK); IS(flags, 0);
    IS(ex->Deactivate(), E_UNEXPECTED);
    TfClientId a = 0, b = 0;
    IS(ex->ActivateEx(&a, 1), S_OK); CHECK(a);
    IS(ex->GetActiveFlags(&flags), S_OK); IS(flags, 0x80000001);
    IS(ex->Activate(&b), S_OK); IS(a, b);
    IS(ex->GetActiveFlags(&flags), S_OK); IS(flags, 0x80000000);
    ITfDocumentMgr *doc = NULL, *focus = NULL;
    IS(ex->GetFocus(&focus), S_FALSE); CHECK(!focus);
    IS(ex->CreateDocumentMgr(&doc), S_OK); CHECK(doc);
    if (doc) {
        IS(ex->SetFocus(doc), S_OK);
        doc->Release();
        IS(ex->GetFocus(&focus), S_OK); CHECK(focus == doc); if (focus) focus->Release();
    }
    IS(ex->Deactivate(), S_OK);
    IS(ex->GetActiveFlags(&flags), S_OK); IS(flags, 0x80000000);
    IS(ex->Deactivate(), S_OK);
    IS(ex->GetActiveFlags(&flags), S_OK); IS(flags, 0);
    IS(ex->GetFocus(&focus), S_FALSE); CHECK(!focus);
    if (base) base->Release();
    ex->Release();
    IS(get_manager(&p), E_FAIL); CHECK(!p);
    CoUninitialize();
    FreeLibrary(m);
}

struct Sink : ITfUIElementSink {
    ULONG refs = 1;
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void **to) override {
        *to = NULL;
        if (iid != IID_IUnknown && iid != IID_ITfUIElementSink) return E_NOINTERFACE;
        *to = this; AddRef(); return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override { return --refs; }
    HRESULT STDMETHODCALLTYPE BeginUIElement(DWORD, BOOL *) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE UpdateUIElement(DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE EndUIElement(DWORD) override { return S_OK; }
};

static void sinks() {
    IS(CoInitialize(NULL), S_OK);
    ITfThreadMgrEx *ex = NULL;
    IS(CoCreateInstance(CLSID_TF_ThreadMgr, NULL, CLSCTX_INPROC_SERVER, IID_ITfThreadMgrEx, (void **)&ex), S_OK);
    if (!ex) { CoUninitialize(); return; }
    ITfSource *source = NULL;
    IS(ex->QueryInterface(IID_ITfSource, (void **)&source), S_OK);
    Sink sink;
    if (source) {
        TfClientId id;
        IS(ex->ActivateEx(&id, 4), S_OK);
        ITfUIElementMgr *ui = NULL;
        IS(ex->QueryInterface(IID_ITfUIElementMgr, (void **)&ui), S_OK);
        if (ui) {
            ITfSource *part = NULL;
            IS(ui->QueryInterface(IID_ITfSource, (void **)&part), S_OK); CHECK(part == source);
            if (part) part->Release();
            IEnumTfUIElements *all = NULL;
            IS(ui->EnumUIElements(&all), S_OK); CHECK(all);
            if (all) {
                ULONG n = 1; ITfUIElement *element = NULL;
                IS(all->Next(1, &element, &n), S_FALSE); IS(n, 0);
                IEnumTfUIElements *copy = NULL;
                IS(all->Clone(&copy), S_OK); CHECK(copy);
                if (copy) {
                    IS(copy->Reset(), S_OK);
                    IS(copy->Skip(1), S_FALSE);
                    copy->Release();
                }
                all->Release();
            }
            ui->Release();
        }
        DWORD a = 0, b = 0, c = 0;
        IS(source->AdviseSink(IID_ITfUIElementSink, &sink, &a), S_OK); IS(sink.refs, 2);
        IS(source->AdviseSink(IID_ITfUIElementSink, &sink, &b), S_OK); IS(sink.refs, 3); CHECK(a != b);
        IS(source->AdviseSink(IID_IUnknown, &sink, &c), 0x80040202); IS(c, 0xffffffff); IS(sink.refs, 3);
        IS(source->UnadviseSink(a), S_OK); IS(sink.refs, 2);
        IS(source->UnadviseSink(a), 0x80040200); IS(sink.refs, 2);
        IS(ex->Deactivate(), S_OK);
        IS(source->UnadviseSink(b), S_OK); IS(sink.refs, 1);
        source->Release();
    }
    ex->Release();
    CoUninitialize();
}

static void profiles() {
    IS(CoInitialize(NULL), S_OK);
    ITfInputProcessorProfiles *p = NULL;
    IS(CoCreateInstance(CLSID_TF_InputProcessorProfiles, NULL, CLSCTX_INPROC_SERVER, IID_ITfInputProcessorProfiles, (void **)&p), S_OK);
    if (!p) { CoUninitialize(); return; }
    HMODULE m = LoadLibraryW(L"msctf.dll");
    typedef HRESULT (WINAPI *Profiles)(ITfInputProcessorProfiles **);
    Profiles make = (Profiles)(void *)GetProcAddress(m, "TF_CreateInputProcessorProfiles");
    CHECK(make);
    if (make) {
        ITfInputProcessorProfiles *q = NULL;
        IS(make(&q), S_OK); CHECK(q == p); if (q) q->Release();
    }
    LANGID lang = 0, *list = NULL; ULONG n = 0;
    IS(p->GetCurrentLanguage(&lang), S_OK); IS(lang, LOWORD(GetKeyboardLayout(0)));
    IS(p->GetLanguageList(&list, &n), S_OK); CHECK(list && n);
    bool found = false;
    if (list) {
        for (ULONG i = 0; i < n; i++) if (list[i] == lang) found = true;
        CoTaskMemFree(list);
    }
    CHECK(found);
    GUID cls = IID_IUnknown, profile = IID_IUnknown;
    IS(p->GetDefaultLanguageProfile(lang, GUID_NULL, &cls, &profile), E_FAIL);
    CHECK(cls == GUID_NULL && profile == GUID_NULL);
    IS(p->GetDefaultLanguageProfile(lang, GUID_TFCAT_TIP_KEYBOARD, &cls, &profile), S_OK);
    if (cls == GUID_NULL) IS(LOWORD(profile.Data1), lang);
    IS(p->GetActiveLanguageProfile(GUID_NULL, &lang, &profile), S_FALSE); IS(lang, 0); CHECK(profile == GUID_NULL);
    p->Release();
    FreeLibrary(m);
    CoUninitialize();
}

static const Test tests[] = { { "managers", managers }, { "sinks", sinks }, { "profiles", profiles } };
MAIN(tests)
