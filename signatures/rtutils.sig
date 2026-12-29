# rtutils.dll: tracing and the event log for the routing service. Tracing is off, as it is on Windows until the registry says otherwise.
dll rtutils.dll 0x194E00000

module everyday -
TraceRegisterExW u32(wstr,u32) partial
TraceRegisterExA u32(str,u32) partial
TraceGetConsoleW u32(u32,ptr) partial
TraceGetConsoleA u32(u32,ptr) partial
TraceDeregisterW u32(u32) partial
TraceDeregisterExW u32(u32,u32) partial
TracePrintfW u32(u32,wstr) partial
TracePrintfExW u32(u32,u32,wstr) partial
TraceVprintfExW u32(u32,u32,wstr,ptr) partial
TracePutsExW u32(u32,u32,wstr) partial
TraceDumpExW u32(u32,u32,ptr,u32,u32,bool,wstr) partial
LogErrorW void(u32,u32,ptr,u32) stub 0 -
LogEventW void(u32,u32,u32,ptr) stub 0 -
RouterLogRegisterW handle(wstr) implemented
RouterLogDeregisterW void(handle) implemented
RouterLogEventW void(handle,u32,u32,u32,ptr,u32) partial
RouterLogEventDataW void(handle,u32,u32,u32,ptr,u32,ptr) stub 0 -
RouterLogEventStringW void(handle,u32,u32,u32,ptr,u32,u32) stub 0 -
RouterLogEventExW void(handle,u32,u32,u32,wstr) stub 0 -
RouterLogEventValistExW void(handle,u32,u32,u32,wstr,ptr) stub 0 -
RouterGetErrorStringW u32(u32,ptr) implemented
TraceDeregisterA u32(u32) partial
TraceDeregisterExA u32(u32,u32) partial
TracePrintfA u32(u32,str) partial
TracePrintfExA u32(u32,u32,str) partial
TraceVprintfExA u32(u32,u32,str,ptr) partial
TracePutsExA u32(u32,u32,str) partial
TraceDumpExA u32(u32,u32,ptr,u32,u32,bool,str) partial
LogErrorA void(u32,u32,ptr,u32) stub 0 -
LogEventA void(u32,u32,u32,ptr) stub 0 -
RouterLogRegisterA handle(str) implemented
RouterLogDeregisterA void(handle) implemented
RouterLogEventA void(handle,u32,u32,u32,ptr,u32) partial
RouterLogEventDataA void(handle,u32,u32,u32,ptr,u32,ptr) stub 0 -
RouterLogEventStringA void(handle,u32,u32,u32,ptr,u32,u32) stub 0 -
RouterLogEventExA void(handle,u32,u32,u32,str) stub 0 -
RouterLogEventValistExA void(handle,u32,u32,u32,str,ptr) stub 0 -
RouterGetErrorStringA u32(u32,ptr) implemented
RouterAssert void(str,str,u32,str) stub 0 -
MprSetupProtocolEnum u32(u32,ptr,ptr) implemented
MprSetupProtocolFree u32(ptr) implemented
