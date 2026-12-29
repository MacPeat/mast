# d3dcompiler_40.dll: the first version with today's names, and with shader model 5.
dll d3dcompiler_40.dll 0x193200000

same d3dcompiler_47.dll DebugSetMute D3DCompile D3DDisassemble D3DDisassemble10Effect D3DGetDebugInfo D3DGetInputAndOutputSignatureBlob D3DGetInputSignatureBlob D3DGetOutputSignatureBlob D3DPreprocess D3DReturnFailure1 D3DStripShader

module d3dold40
D3DReflect i32(ptr,u64,ptr,ptr) @10 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dreflect

ordinals DebugSetMute@1 D3DCompile@2 D3DDisassemble@3 D3DDisassemble10Effect@4 D3DGetDebugInfo@5 D3DGetInputAndOutputSignatureBlob@6 D3DGetInputSignatureBlob@7 D3DGetOutputSignatureBlob@8 D3DPreprocess@9 D3DReturnFailure1@11 D3DStripShader@12
