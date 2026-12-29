// Copyright 2026 MetalSharp
// SPDX-License-Identifier: AGPL-3.0-only
//
// tests/graphics/layouts.sh: where the elements of a vertex are, if the program leaves that to Direct3D (APPEND_ALIGNED_ELEMENT): behind
// the element before in the same slot, at a multiple of the element's size, or of 4 if that is less. Each pair of formats is drawn as one
// point with six elements in two slots, one for each vertex and one for each instance, into textures of floats. What comes back has to be
// what the bytes say, which is worked out here. Shaders that leave some of the elements out, or name them in another order, count too: an
// element that no shader reads still has its place. No window is opened.
#include <windows.h>
#include <d3d11.h>
#include <d3d12.h>
#include <d3dcompiler.h>
#include <dxcapi.h>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

static const UINT APPEND = 0xFFFFFFFF, PARTS = 6;
#ifndef WRONG // -DWRONG=4 tells wrong places, to see that this test finds them
#define WRONG 0
#endif
enum Kind { FLOAT32, FLOAT16, UNORM8, UNORM16, SNORM16, TEN, ELEVEN };
struct Format { DXGI_FORMAT format; UINT size, count; Kind kind; const char *name; };
static const Format formats[] = {
    { DXGI_FORMAT_R32G32B32A32_FLOAT, 16, 4, FLOAT32, "RGBA32F" }, { DXGI_FORMAT_R32G32B32_FLOAT, 12, 3, FLOAT32, "RGB32F" }, { DXGI_FORMAT_R32G32_FLOAT, 8, 2, FLOAT32, "RG32F" },
    { DXGI_FORMAT_R32_FLOAT, 4, 1, FLOAT32, "R32F" }, { DXGI_FORMAT_R16G16B16A16_FLOAT, 8, 4, FLOAT16, "RGBA16F" }, { DXGI_FORMAT_R16G16B16A16_SNORM, 8, 4, SNORM16, "RGBA16S" },
    { DXGI_FORMAT_R16G16B16A16_UNORM, 8, 4, UNORM16, "RGBA16" }, { DXGI_FORMAT_R16G16_FLOAT, 4, 2, FLOAT16, "RG16F" }, { DXGI_FORMAT_R16G16_SNORM, 4, 2, SNORM16, "RG16S" }, { DXGI_FORMAT_R8G8B8A8_UNORM, 4, 4, UNORM8, "RGBA8" },
    { DXGI_FORMAT_R10G10B10A2_UNORM, 4, 4, TEN, "RGB10A2" }, { DXGI_FORMAT_R11G11B10_FLOAT, 4, 3, ELEVEN, "RG11B10F" }, { DXGI_FORMAT_R16_UNORM, 2, 1, UNORM16, "R16" },
    { DXGI_FORMAT_R8G8_UNORM, 2, 2, UNORM8, "RG8" }, { DXGI_FORMAT_R8_UNORM, 1, 1, UNORM8, "R8" },
};
// What the vertex shader reads, one bit for each element, whether it only names the others or doesn't have them, and whether a geometry
// shader follows. Every other one names them backwards.
struct Reader { UINT reads; bool names, geometry; };
static const Reader readers[] = { { 63, false, false }, { 63, false, false }, { 62, false, false }, { 29, false, false }, { 58, false, false }, { 37, false, false }, { 23, true, false }, { 50, true, false }, { 63, false, true }, { 54, false, true } };
static const UINT FORMATS = sizeof formats / sizeof *formats, PAIRS = FORMATS * FORMATS, READERS = sizeof readers / sizeof *readers, CASES = PAIRS * READERS;
struct Element { const Format *f; UINT slot, at; };
// `second` is the slot of the elements for each instance: with nothing in the slots between, as Forza Horizon 4's trees have it, or behind the first.
struct Case { Element e[PARTS]; UINT stride[2], second; };

static uint8_t bytes[2][512];
static Case make(const UINT whole) {
    const UINT n = whole % PAIRS;
    const Format *a = &formats[n / FORMATS], *b = &formats[n % FORMATS];
    // One after the other, by turns, as "before" means the one in the same slot, and one element with five.
    static const UINT slots[3][PARTS] = { { 0, 0, 0, 1, 1, 1 }, { 0, 1, 0, 1, 0, 1 }, { 0, 1, 1, 1, 1, 1 } }, seconds[] = { 1, 2, 7 };
    Case c = {};
    for (UINT k = 0; k < PARTS; k++) c.e[k] = { k & 1 ? b : a, slots[whole % 3][k], 0 };
    c.second = seconds[whole / 3 % 3];
    UINT end[2] = {};
    for (Element &e : c.e) {
        UINT to = e.f->size < 4 ? e.f->size : 4;
        e.at = (end[e.slot] + to - 1) / to * to;
        end[e.slot] = e.at + e.f->size;
    }
    for (int i = 0; i < 2; i++) c.stride[i] = (end[i] + 3) / 4 * 4;
    return c;
}
static float small_float(UINT v, UINT mantissa) { // no sign, five bits of exponent
    UINT e = v >> mantissa, m = v & ((1u << mantissa) - 1);
    if (e == 31) return m ? NAN : INFINITY;
    return e ? std::ldexp(1.0f + float(m) / float(1u << mantissa), int(e) - 15) : std::ldexp(float(m) / float(1u << mantissa), -14);
}
static void wanted(const Format &f, const uint8_t *p, float out[4]) {
    out[0] = out[1] = out[2] = 0; out[3] = 1;
    uint32_t all; memcpy(&all, p, 4);
    for (UINT i = 0; i < f.count; i++) {
        uint16_t half; memcpy(&half, p + 2 * i, 2);
        switch (f.kind) {
        case FLOAT32: memcpy(&out[i], p + 4 * i, 4); break;
        case FLOAT16: out[i] = (half & 0x8000 ? -1.0f : 1.0f) * small_float(half & 0x7FFF, 10); break;
        case UNORM8: out[i] = p[i] / 255.0f; break;
        case UNORM16: out[i] = half / 65535.0f; break;
        case SNORM16: out[i] = std::fmax(int16_t(half) / 32767.0f, -1.0f); break;
        case TEN: out[i] = i < 3 ? (all >> (10 * i) & 1023) / 1023.0f : (all >> 30) / 3.0f; break;
        case ELEVEN: out[i] = i < 2 ? small_float(all >> (11 * i) & 2047, 6) : small_float(all >> 22, 5); break;
        }
    }
}
static bool same(float a, float b) { return a == b || (a != a && b != b) || std::fabs(a - b) <= 2e-4f * std::fmax(std::fabs(a), std::fabs(b)) + 1e-6f; }
// The point is of vertex 1 and instance 1, so that the strides count too.
static int judge(const char *mode, const std::vector<float> &got) { // CASES * PARTS * 4
    int wrong = 0, cases = 0, looked = 0;
    for (UINT n = 0; n < CASES; n++) {
        Case c = make(n);
        bool bad = false;
        for (UINT k = 0; k < PARTS; k++) {
            float want[4];
            const Element &e = c.e[k];
            if (!(readers[n / PAIRS].reads >> k & 1)) continue;
            looked++;
            wanted(*e.f, bytes[e.slot] + c.stride[e.slot] + e.at, want);
            const float *g = &got[(n * PARTS + k) * 4];
            bool ok = true;
            for (int i = 0; i < 4; i++) ok = ok && same(g[i], want[i]);
            if (ok) continue;
            wrong++;
            if (!bad && cases < 6) printf("  %s, reader %u, %s and %s: element %u (%s, slot %u, at %u, the second is %u) is %g %g %g %g instead of %g %g %g %g\n", mode, n / PAIRS, formats[n % PAIRS / FORMATS].name, formats[n % FORMATS].name, k, e.f->name, e.slot, e.at, c.second,
                g[0], g[1], g[2], g[3], want[0], want[1], want[2], want[3]);
            bad = true;
        }
        cases += bad;
    }
    printf("layouts, %s: %d wrong of %d, in %d of %u cases\n", mode, wrong, looked, cases, CASES);
    return wrong;
}

static const char shaders[] =
    "struct V { float4 at : SV_Position; nointerpolation float4 v[6] : V; };\n"
    "struct P { float4 v[6] : SV_Target; };\n"
    "P ps(V i) { P o; o.v[0] = i.v[0]; o.v[1] = i.v[1]; o.v[2] = i.v[2]; o.v[3] = i.v[3]; o.v[4] = i.v[4]; o.v[5] = i.v[5]; return o; }\n"
    "[maxvertexcount(1)] void gs(point V i[1], inout PointStream<V> to) { to.Append(i[0]); }\n";
// With a dxcompiler.dll, which the second word names, the shaders are of model 6: DXIL, which engines read by another way than model 5's.
static IDxcCompiler3 *newer;
static ID3DBlob *compiled(const std::string &text, const char *entry, const char *target) {
    ID3DBlob *code = nullptr, *errors = nullptr;
    if (newer) {
        std::wstring e(entry, entry + strlen(entry)), t(target, target + 2);
        t += L"_6_0";
        const wchar_t *words[] = { L"-E", e.c_str(), L"-T", t.c_str() };
        DxcBuffer from = { text.data(), text.size(), DXC_CP_UTF8 };
        IDxcResult *result = nullptr; IDxcBlob *made = nullptr; HRESULT status = E_FAIL;
        if (FAILED(newer->Compile(&from, words, 4, nullptr, IID_PPV_ARGS(&result))) || FAILED(result->GetStatus(&status)) || FAILED(status) || FAILED(result->GetResult(&made)) || !made) { printf("%s isn't compiled as model 6, 0x%08lx\n", entry, status); exit(2); }
        D3DCreateBlob(made->GetBufferSize(), &code);
        memcpy(code->GetBufferPointer(), made->GetBufferPointer(), made->GetBufferSize());
        return code;
    }
    HRESULT r = D3DCompile(text.data(), text.size(), "layouts", nullptr, nullptr, entry, target, 0, 0, &code, &errors);
    if (FAILED(r)) { printf("%s: 0x%08lx %s\n", entry, r, errors ? (char *)errors->GetBufferPointer() : ""); exit(2); }
    return code;
}
static ID3DBlob *compile(const char *entry, const char *target) { return compiled(shaders, entry, target); }
static ID3DBlob *reader(UINT n) {
    const Reader &r = readers[n];
    std::string in, out;
    for (UINT i = 0; i < PARTS; i++) {
        UINT k = n & 1 ? PARTS - 1 - i : i;
        const std::string name = std::to_string(k);
        if (r.names || r.reads >> k & 1) in += (in.empty() ? "float4 a" : ", float4 a") + name + " : A" + name;
        out += "o.v[" + name + "] = " + (r.reads >> k & 1 ? "a" + name : std::string("0")) + "; ";
    }
    return compiled(std::string(shaders) + "V vs(" + in + ") { V o; o.at = float4(0, 0, 0.5, 1); " + out + "return o; }\n", "vs", "vs_5_0");
}
static void need(HRESULT r, const char *what) { if (FAILED(r)) { printf("%s: 0x%08lx\n", what, r); fflush(stdout); exit(2); } }
template <class E, class C> static void elements(const Case &c, bool append, E (&d)[PARTS], C vertex, C instance) {
    for (UINT k = 0; k < PARTS; k++) d[k] = { "A", k, c.e[k].f->format, c.e[k].slot ? c.second : 0, append ? APPEND : c.e[k].at + WRONG, c.e[k].slot ? instance : vertex, c.e[k].slot };
}

// Direct3D 12.
enum Way { PLAIN, STREAM, LIBRARY, LIBRARY1 };
template <int TYPE, class T> struct alignas(void *) Sub { int type = TYPE; T value; };
struct Stream { // the numbers are those of D3D12_PIPELINE_STATE_SUBOBJECT_TYPE
    Sub<0, ID3D12RootSignature *> root;
    Sub<9, UINT> mask;
    Sub<1, D3D12_SHADER_BYTECODE> vs;
    Sub<2, D3D12_SHADER_BYTECODE> ps;
    Sub<5, D3D12_SHADER_BYTECODE> gs;
    Sub<8, D3D12_BLEND_DESC> blend;
    Sub<10, D3D12_RASTERIZER_DESC> raster;
    Sub<12, D3D12_INPUT_LAYOUT_DESC> layout;
    Sub<14, D3D12_PRIMITIVE_TOPOLOGY_TYPE> topology;
    Sub<15, D3D12_RT_FORMAT_ARRAY> targets;
    Sub<17, DXGI_SAMPLE_DESC> samples;
};
static int with12(const char *mode, bool append, Way way) {
    ID3D12Device *d; need(D3D12CreateDevice(nullptr, D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&d)), "D3D12CreateDevice");
    ID3D12Device2 *d2 = nullptr;
    ID3D12PipelineLibrary1 *library = nullptr;
    if (way != PLAIN) need(d->QueryInterface(IID_PPV_ARGS(&d2)), "ID3D12Device2");
    if (way >= LIBRARY) {
        HRESULT r = d2->CreatePipelineLibrary(nullptr, 0, IID_PPV_ARGS(&library));
        if (FAILED(r)) { printf("layouts, %s: no pipeline library here, 0x%08lx\n", mode, r); return 0; }
    }
    ID3D12CommandQueue *queue; D3D12_COMMAND_QUEUE_DESC qd = {}; need(d->CreateCommandQueue(&qd, IID_PPV_ARGS(&queue)), "CreateCommandQueue");
    ID3D12CommandAllocator *memory; need(d->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&memory)), "CreateCommandAllocator");
    ID3D12GraphicsCommandList *list; need(d->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, memory, nullptr, IID_PPV_ARGS(&list)), "CreateCommandList");
    D3D12_ROOT_SIGNATURE_DESC rd = {}; rd.Flags = D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;
    ID3DBlob *text, *errors; need(D3D12SerializeRootSignature(&rd, D3D_ROOT_SIGNATURE_VERSION_1, &text, &errors), "D3D12SerializeRootSignature");
    ID3D12RootSignature *root; need(d->CreateRootSignature(0, text->GetBufferPointer(), text->GetBufferSize(), IID_PPV_ARGS(&root)), "CreateRootSignature");
    auto buffer = [&](D3D12_HEAP_TYPE type, UINT64 size, D3D12_RESOURCE_STATES state) {
        D3D12_HEAP_PROPERTIES h = {}; h.Type = type;
        D3D12_RESOURCE_DESC r = {}; r.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER; r.Width = size; r.Height = r.DepthOrArraySize = r.MipLevels = 1; r.SampleDesc.Count = 1; r.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
        ID3D12Resource *o; need(d->CreateCommittedResource(&h, D3D12_HEAP_FLAG_NONE, &r, state, nullptr, IID_PPV_ARGS(&o)), "a buffer"); return o;
    };
    ID3D12Resource *vertices = buffer(D3D12_HEAP_TYPE_UPLOAD, sizeof bytes, D3D12_RESOURCE_STATE_GENERIC_READ);
    void *p; need(vertices->Map(0, nullptr, &p), "Map"); memcpy(p, bytes, sizeof bytes); vertices->Unmap(0, nullptr);
    D3D12_DESCRIPTOR_HEAP_DESC hd = {}; hd.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV; hd.NumDescriptors = PARTS;
    ID3D12DescriptorHeap *views; need(d->CreateDescriptorHeap(&hd, IID_PPV_ARGS(&views)), "CreateDescriptorHeap");
    ID3D12Resource *targets[PARTS]; D3D12_CPU_DESCRIPTOR_HANDLE rtv[PARTS];
    for (UINT k = 0; k < PARTS; k++) {
        D3D12_HEAP_PROPERTIES h = {}; h.Type = D3D12_HEAP_TYPE_DEFAULT;
        D3D12_RESOURCE_DESC r = {}; r.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D; r.Width = CASES; r.Height = r.DepthOrArraySize = r.MipLevels = 1; r.Format = DXGI_FORMAT_R32G32B32A32_FLOAT; r.SampleDesc.Count = 1; r.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;
        need(d->CreateCommittedResource(&h, D3D12_HEAP_FLAG_NONE, &r, D3D12_RESOURCE_STATE_RENDER_TARGET, nullptr, IID_PPV_ARGS(&targets[k])), "a target");
        rtv[k] = views->GetCPUDescriptorHandleForHeapStart(); rtv[k].ptr += k * d->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
        d->CreateRenderTargetView(targets[k], nullptr, rtv[k]);
        const float nothing[4] = { -9, -9, -9, -9 }; list->ClearRenderTargetView(rtv[k], nothing, 0, nullptr);
    }
    list->OMSetRenderTargets(PARTS, rtv, FALSE, nullptr);
    list->SetGraphicsRootSignature(root);
    list->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_POINTLIST);
    ID3DBlob *code[READERS], *ps = compile("ps", "ps_5_0"), *gs = compile("gs", "gs_5_0");
    for (UINT i = 0; i < READERS; i++) code[i] = reader(i);
    std::vector<ID3D12PipelineState *> states;
    for (UINT n = 0; n < CASES; n++) {
        Case c = make(n);
        const bool geometry = readers[n / PAIRS].geometry;
        ID3DBlob *vs = code[n / PAIRS];
        D3D12_INPUT_ELEMENT_DESC e[PARTS]; elements(c, append, e, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, D3D12_INPUT_CLASSIFICATION_PER_INSTANCE_DATA);
        D3D12_GRAPHICS_PIPELINE_STATE_DESC g = {};
        g.pRootSignature = root; g.VS = { vs->GetBufferPointer(), vs->GetBufferSize() }; g.PS = { ps->GetBufferPointer(), ps->GetBufferSize() }; if (geometry) g.GS = { gs->GetBufferPointer(), gs->GetBufferSize() };
        g.SampleMask = ~0u; g.RasterizerState.FillMode = D3D12_FILL_MODE_SOLID; g.RasterizerState.CullMode = D3D12_CULL_MODE_NONE; g.RasterizerState.DepthClipEnable = TRUE;
        g.InputLayout = { e, PARTS }; g.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_POINT; g.NumRenderTargets = PARTS; g.SampleDesc.Count = 1;
        for (auto &t : g.BlendState.RenderTarget) { t.SrcBlend = t.SrcBlendAlpha = D3D12_BLEND_ONE; t.DestBlend = t.DestBlendAlpha = D3D12_BLEND_ZERO; t.BlendOp = t.BlendOpAlpha = D3D12_BLEND_OP_ADD; t.LogicOp = D3D12_LOGIC_OP_NOOP; t.RenderTargetWriteMask = 15; }
        for (UINT k = 0; k < PARTS; k++) g.RTVFormats[k] = DXGI_FORMAT_R32G32B32A32_FLOAT;
        Stream s = {};
        s.root.value = root; s.mask.value = ~0u; s.vs.value = g.VS; s.ps.value = g.PS; s.gs.value = g.GS; s.blend.value = g.BlendState; s.raster.value = g.RasterizerState; s.layout.value = g.InputLayout;
        s.topology.value = g.PrimitiveTopologyType; s.targets.value.NumRenderTargets = PARTS; memcpy(s.targets.value.RTFormats, g.RTVFormats, sizeof g.RTVFormats); s.samples.value = g.SampleDesc;
        D3D12_PIPELINE_STATE_STREAM_DESC sd = { sizeof s, &s };
        ID3D12PipelineState *state = nullptr;
        if (way == PLAIN || way == LIBRARY) need(d->CreateGraphicsPipelineState(&g, IID_PPV_ARGS(&state)), "CreateGraphicsPipelineState");
        else need(d2->CreatePipelineState(&sd, IID_PPV_ARGS(&state)), "CreatePipelineState");
        // What the library gives back is asked for with the program's own description again.
        if (way >= LIBRARY) {
            wchar_t name[16]; swprintf(name, 16, L"%u", n);
            need(library->StorePipeline(name, state), "StorePipeline");
            state = nullptr;
            need(way == LIBRARY ? library->LoadGraphicsPipeline(name, &g, IID_PPV_ARGS(&state)) : library->LoadPipeline(name, &sd, IID_PPV_ARGS(&state)), "the library's pipeline");
        }
        for (UINT k = 0; k < PARTS; k++) if (append && e[k].AlignedByteOffset != APPEND) { printf("the program's description was changed\n"); exit(2); }
        states.push_back(state);
        D3D12_VERTEX_BUFFER_VIEW v[8] = {};
        for (UINT i = 0; i < 2; i++) v[i ? c.second : 0] = { vertices->GetGPUVirtualAddress() + i * sizeof bytes[0], sizeof bytes[0], c.stride[i] };
        D3D12_VIEWPORT port = { float(n), 0, 1, 1, 0, 1 }; D3D12_RECT rect = { LONG(n), 0, LONG(n + 1), 1 };
        list->SetPipelineState(state); list->IASetVertexBuffers(0, 8, v); list->RSSetViewports(1, &port); list->RSSetScissorRects(1, &rect);
        list->DrawInstanced(1, 1, 1, 1);
    }
    const UINT row = (CASES * 16 + 255) / 256 * 256;
    ID3D12Resource *back = buffer(D3D12_HEAP_TYPE_READBACK, row * PARTS, D3D12_RESOURCE_STATE_COPY_DEST);
    for (UINT k = 0; k < PARTS; k++) {
        D3D12_RESOURCE_BARRIER b = {}; b.Transition = { targets[k], 0, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_COPY_SOURCE }; list->ResourceBarrier(1, &b);
        D3D12_TEXTURE_COPY_LOCATION to = {}, from = {};
        to.pResource = back; to.Type = D3D12_TEXTURE_COPY_TYPE_PLACED_FOOTPRINT; to.PlacedFootprint = { k * row, { DXGI_FORMAT_R32G32B32A32_FLOAT, CASES, 1, 1, row } };
        from.pResource = targets[k]; from.Type = D3D12_TEXTURE_COPY_TYPE_SUBRESOURCE_INDEX;
        list->CopyTextureRegion(&to, 0, 0, 0, &from, nullptr);
    }
    need(list->Close(), "Close");
    ID3D12CommandList *lists[] = { list }; queue->ExecuteCommandLists(1, lists);
    ID3D12Fence *fence; need(d->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence)), "CreateFence");
    HANDLE done = CreateEventW(nullptr, FALSE, FALSE, nullptr); fence->SetEventOnCompletion(1, done); queue->Signal(fence, 1);
    if (WaitForSingleObject(done, 60000)) { printf("the GPU isn't done after a minute\n"); exit(2); }
    need(back->Map(0, nullptr, &p), "Map");
    std::vector<float> got(CASES * PARTS * 4);
    for (UINT n = 0; n < CASES; n++) for (UINT k = 0; k < PARTS; k++) memcpy(&got[(n * PARTS + k) * 4], (char *)p + k * row + n * 16, 16);
    return judge(mode, got);
}

static const char *compiler;
static int with6(const char *mode, bool append) {
    HMODULE dll = compiler ? LoadLibraryA(compiler) : nullptr;
    if (compiler) need(dll ? S_OK : HRESULT_FROM_WIN32(GetLastError()), compiler);
    if (!dll) { printf("layouts, %s: no dxcompiler.dll was named\n", mode); return 0; }
    auto create = (DxcCreateInstanceProc)(void *)GetProcAddress(dll, "DxcCreateInstance");
    need(create ? create(CLSID_DxcCompiler, IID_PPV_ARGS(&newer)) : E_NOINTERFACE, "DxcCreateInstance");
    return with12(mode, append, PLAIN);
}

static int with11(const char *mode, bool append) {
    ID3D11Device *d; ID3D11DeviceContext *c;
    need(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0, D3D11_SDK_VERSION, &d, nullptr, &c), "D3D11CreateDevice");
    D3D11_BUFFER_DESC bd = { sizeof bytes[0], D3D11_USAGE_DEFAULT, D3D11_BIND_VERTEX_BUFFER, 0, 0, 0 };
    ID3D11Buffer *vertices[2];
    for (int i = 0; i < 2; i++) { D3D11_SUBRESOURCE_DATA s = { bytes[i], 0, 0 }; need(d->CreateBuffer(&bd, &s, &vertices[i]), "CreateBuffer"); }
    ID3D11Texture2D *targets[PARTS]; ID3D11RenderTargetView *views[PARTS];
    D3D11_TEXTURE2D_DESC td = { CASES, 1, 1, 1, DXGI_FORMAT_R32G32B32A32_FLOAT, { 1, 0 }, D3D11_USAGE_DEFAULT, D3D11_BIND_RENDER_TARGET, 0, 0 };
    for (UINT k = 0; k < PARTS; k++) {
        need(d->CreateTexture2D(&td, nullptr, &targets[k]), "a target"); need(d->CreateRenderTargetView(targets[k], nullptr, &views[k]), "CreateRenderTargetView");
        const float nothing[4] = { -9, -9, -9, -9 }; c->ClearRenderTargetView(views[k], nothing);
    }
    ID3DBlob *code[READERS], *ps = compile("ps", "ps_5_0"), *gs = compile("gs", "gs_5_0");
    ID3D11VertexShader *v[READERS]; ID3D11PixelShader *x; ID3D11GeometryShader *g;
    for (UINT i = 0; i < READERS; i++) { code[i] = reader(i); need(d->CreateVertexShader(code[i]->GetBufferPointer(), code[i]->GetBufferSize(), nullptr, &v[i]), "CreateVertexShader"); }
    need(d->CreateGeometryShader(gs->GetBufferPointer(), gs->GetBufferSize(), nullptr, &g), "CreateGeometryShader");
    need(d->CreatePixelShader(ps->GetBufferPointer(), ps->GetBufferSize(), nullptr, &x), "CreatePixelShader");
    c->PSSetShader(x, nullptr, 0); c->OMSetRenderTargets(PARTS, views, nullptr); c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_POINTLIST);
    for (UINT n = 0; n < CASES; n++) {
        Case s = make(n);
        ID3DBlob *vs = code[n / PAIRS];
        c->VSSetShader(v[n / PAIRS], nullptr, 0); c->GSSetShader(readers[n / PAIRS].geometry ? g : nullptr, nullptr, 0);
        D3D11_INPUT_ELEMENT_DESC e[PARTS]; elements(s, append, e, D3D11_INPUT_PER_VERTEX_DATA, D3D11_INPUT_PER_INSTANCE_DATA);
        ID3D11InputLayout *layout; need(d->CreateInputLayout(e, PARTS, vs->GetBufferPointer(), vs->GetBufferSize(), &layout), "CreateInputLayout");
        UINT zero[8] = {}, strides[8] = {}; ID3D11Buffer *all[8] = {}; D3D11_VIEWPORT port = { float(n), 0, 1, 1, 0, 1 };
        c->IASetInputLayout(layout); all[0] = vertices[0]; strides[0] = s.stride[0]; all[s.second] = vertices[1]; strides[s.second] = s.stride[1];
        c->IASetVertexBuffers(0, 8, all, strides, zero); c->RSSetViewports(1, &port);
        c->DrawInstanced(1, 1, 1, 1);
        layout->Release();
    }
    std::vector<float> got(CASES * PARTS * 4);
    td.Usage = D3D11_USAGE_STAGING; td.BindFlags = 0; td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    for (UINT k = 0; k < PARTS; k++) {
        ID3D11Texture2D *back; need(d->CreateTexture2D(&td, nullptr, &back), "a copy"); c->CopyResource(back, targets[k]);
        D3D11_MAPPED_SUBRESOURCE m; need(c->Map(back, 0, D3D11_MAP_READ, 0, &m), "Map");
        for (UINT n = 0; n < CASES; n++) memcpy(&got[(n * PARTS + k) * 4], (char *)m.pData + n * 16, 16);
        c->Unmap(back, 0); back->Release();
    }
    return judge(mode, got);
}

int main(int count, char **a) {
    if (count > 2) compiler = a[2];
    // No byte is so high that a float would be endless or no number.
    for (int i = 0; i < 2; i++) for (UINT k = 0; k < sizeof bytes[0]; k++) bytes[i][k] = uint8_t(0x21 + (k * 7 + i * 29) % 83);
    static const struct { const char *name; int (*run)(const char *); } all[] = {
        { "12-told", [](const char *m) { return with12(m, false, PLAIN); } }, { "12-appended", [](const char *m) { return with12(m, true, PLAIN); } }, { "12-stream", [](const char *m) { return with12(m, true, STREAM); } },
        { "12-library", [](const char *m) { return with12(m, true, LIBRARY); } }, { "12-library1", [](const char *m) { return with12(m, true, LIBRARY1); } },
        { "12-told6", [](const char *m) { return with6(m, false); } }, { "12-appended6", [](const char *m) { return with6(m, true); } },
        { "11-told", [](const char *m) { return with11(m, false); } }, { "11-appended", [](const char *m) { return with11(m, true); } } };
    for (auto &w : all) if (count > 1 && !strcmp(a[1], w.name)) { int wrong = w.run(w.name); fflush(stdout); return wrong != 0; }
    return 2;
}
