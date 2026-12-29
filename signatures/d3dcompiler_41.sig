# d3dcompiler_41.dll: as d3dcompiler_40.dll, with one function more.
dll d3dcompiler_41.dll 0x193400000

same d3dcompiler_47.dll D3DAssemble DebugSetMute D3DCompile D3DDisassemble D3DDisassemble10Effect D3DGetDebugInfo D3DGetInputAndOutputSignatureBlob D3DGetInputSignatureBlob D3DGetOutputSignatureBlob D3DPreprocess D3DReturnFailure1 D3DStripShader

module d3dold
D3DReflect i32(ptr,u64,ptr,ptr) @11 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dreflect

ordinals D3DAssemble@1 DebugSetMute@2 D3DCompile@3 D3DDisassemble@4 D3DDisassemble10Effect@5 D3DGetDebugInfo@6 D3DGetInputAndOutputSignatureBlob@7 D3DGetInputSignatureBlob@8 D3DGetOutputSignatureBlob@9 D3DPreprocess@10 D3DReturnFailure1@12 D3DStripShader@13
