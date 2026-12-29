# d3dcompiler_43.dll: as d3dcompiler_42.dll, with four functions more; the last of DirectX's own runtime, of June 2010.
dll d3dcompiler_43.dll 0x193800000

same d3dcompiler_47.dll D3DAssemble DebugSetMute D3DCompile D3DCompressShaders D3DCreateBlob D3DDecompressShaders D3DDisassemble D3DDisassemble10Effect D3DGetBlobPart D3DGetDebugInfo D3DGetInputAndOutputSignatureBlob D3DGetInputSignatureBlob D3DGetOutputSignatureBlob D3DPreprocess D3DReturnFailure1 D3DStripShader

module d3dold43
D3DReflect i32(ptr,u64,ptr,ptr) @15 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dreflect

ordinals D3DAssemble@1 DebugSetMute@2 D3DCompile@3 D3DCompressShaders@4 D3DCreateBlob@5 D3DDecompressShaders@6 D3DDisassemble@7 D3DDisassemble10Effect@8 D3DGetBlobPart@9 D3DGetDebugInfo@10 D3DGetInputAndOutputSignatureBlob@11 D3DGetInputSignatureBlob@12 D3DGetOutputSignatureBlob@13 D3DPreprocess@14 D3DReturnFailure1@16 D3DStripShader@17
