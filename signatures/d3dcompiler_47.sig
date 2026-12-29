# d3dcompiler_47.dll: compiles shaders from HLSL, and reads them.
dll d3dcompiler_47.dll 0x190400000

module d3dcompiler d3dcompiler
D3DAssemble i32(ptr,u64,str,ptr,ptr,u32,ptr,ptr) @1 partial -
DebugSetMute void() @2 implemented -
D3DCompile i32(ptr,u64,str,ptr,ptr,str,str,u32,u32,ptr,ptr) @3 partial https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dcompile
D3DCompile2 i32(ptr,u64,str,ptr,ptr,str,str,u32,u32,u32,ptr,u64,ptr,ptr) @4 partial https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dcompile2
D3DCompileFromFile i32(wstr,ptr,ptr,str,str,u32,u32,ptr,ptr) @5 partial https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dcompilefromfile
D3DCompressShaders i32(u32,ptr,u32,ptr) @6 partial https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dcompressshaders
D3DCreateBlob i32(u64,ptr) @7 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dcreateblob
D3DCreateFunctionLinkingGraph i32(u32,ptr) @8 partial https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dcreatefunctionlinkinggraph
D3DCreateLinker i32(ptr) @9 partial https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dcreatelinker
D3DDecompressShaders i32(ptr,u64,u32,u32,ptr,u32,ptr,ptr) @10 partial https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3ddecompressshaders
D3DDisassemble i32(ptr,u64,u32,str,ptr) @11 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3ddisassemble
D3DDisassemble10Effect i32(ptr,u32,ptr) @12 partial https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3ddisassemble10effect
D3DDisassemble11Trace i32(ptr,u64,ptr,u32,u32,u32,ptr) @13 partial -
D3DDisassembleRegion i32(ptr,u64,u32,str,u64,u64,ptr,ptr) @14 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3ddisassembleregion
D3DGetBlobPart i32(ptr,u64,u32,u32,ptr) @15 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dgetblobpart
D3DGetDebugInfo i32(ptr,u64,ptr) @16 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dgetdebuginfo
D3DGetInputAndOutputSignatureBlob i32(ptr,u64,ptr) @17 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dgetinputandoutputsignatureblob
D3DGetInputSignatureBlob i32(ptr,u64,ptr) @18 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dgetinputsignatureblob
D3DGetOutputSignatureBlob i32(ptr,u64,ptr) @19 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dgetoutputsignatureblob
D3DGetTraceInstructionOffsets i32(ptr,u64,u32,u64,u64,ptr,ptr) @20 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dgettraceinstructionoffsets
D3DLoadModule i32(ptr,u64,ptr) @21 partial https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dloadmodule
D3DPreprocess i32(ptr,u64,str,ptr,ptr,ptr,ptr) @22 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dpreprocess
D3DReadFileToBlob i32(wstr,ptr) @23 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dreadfiletoblob
D3DReflect i32(ptr,u64,ptr,ptr) @24 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dreflect
D3DReflectLibrary i32(ptr,u64,ptr,ptr) @25 partial https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dreflectlibrary
D3DReturnFailure1 i32(u32,u32,u32) @26 implemented -
D3DSetBlobPart i32(ptr,u64,u32,u32,ptr,u64,ptr) @27 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dsetblobpart
D3DStripShader i32(ptr,u64,u32,ptr) @28 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dstripshader
D3DWriteBlobToFile i32(ptr,wstr,bool) @29 implemented https://learn.microsoft.com/en-us/windows/win32/direct3dhlsl/d3dwriteblobtofile
