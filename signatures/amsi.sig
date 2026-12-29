# amsi.dll: the way to a program against malware, of which there is none.
dll amsi.dll 0x194400000

module everyday amsi
AmsiInitialize i32(wstr,ptr) implemented
AmsiUninitialize void(ptr) implemented
AmsiOpenSession i32(ptr,ptr) implemented
AmsiCloseSession void(ptr,ptr) implemented
AmsiScanBuffer i32(ptr,ptr,u32,wstr,ptr,ptr) partial
AmsiScanString i32(ptr,wstr,wstr,ptr,ptr) partial
AmsiNotifyOperation i32(ptr,ptr,u32,wstr,ptr) partial
