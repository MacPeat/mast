# wofutil.dll: the overlay filter for files in a .wim or compressed. Its driver isn't there: ERROR_INVALID_FUNCTION.
dll wofutil.dll 0x194C00000

module everyday wofapi
WofShouldCompressBinaries bool(wstr,ptr) implemented
WofGetDriverVersion i32(handle,u32,ptr) stub 0x80070001 -
WofIsExternalFile i32(wstr,ptr,ptr,ptr,ptr) implemented
WofSetFileDataLocation i32(handle,u32,ptr,u32) stub 0x80070001 -
WofEnumEntries i32(wstr,u32,ptr,ptr) stub 0x80070001 -
WofWimAddEntry i32(wstr,wstr,u32,u32,ptr) stub 0x80070001 -
WofWimEnumFiles i32(wstr,i64,ptr,ptr) stub 0x80070001 -
WofWimSuspendEntry i32(wstr,i64) stub 0x80070001 -
WofWimRemoveEntry i32(wstr,i64) stub 0x80070001 -
WofWimUpdateEntry i32(wstr,i64,wstr) stub 0x80070001 -
WofFileEnumFiles i32(wstr,u32,ptr,ptr) stub 0x80070001 -
