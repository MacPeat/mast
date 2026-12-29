# d3dcompiler_33.dll: the shader compiler of DirectX's runtime of April 2007. Versions 33 to 39 have these names for its functions.
dll d3dcompiler_33.dll 0x192400000

same d3dcompiler_47.dll D3DGetInputAndOutputSignatureBlob D3DGetInputSignatureBlob D3DGetOutputSignatureBlob DebugSetMute

module d3dold
D3DCompileFromMemory i32(ptr,u64,str,ptr,ptr,str,str,u32,u32,ptr,ptr) @1 partial -
D3DDisassembleCode i32(ptr,u64,bool,str,ptr) @2 implemented -
D3DDisassembleEffect i32(ptr,bool,ptr) @3 partial -
D3DGetCodeDebugInfo i32(ptr,u64,ptr) @4 implemented -
D3DPreprocessFromMemory i32(ptr,u64,str,ptr,ptr,ptr,ptr) @8 implemented -
D3DReflectCode i32(ptr,ptr,u64,ptr) @9 implemented -

ordinals D3DGetInputAndOutputSignatureBlob@5 D3DGetInputSignatureBlob@6 D3DGetOutputSignatureBlob@7 DebugSetMute@10
