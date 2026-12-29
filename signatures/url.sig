# url.dll: opens web links, as rundll32's argument. The names with A are the same functions.
dll url.dll 0x193A00000

module url
FileProtocolHandler void(handle,handle,str,i32) implemented -
OpenURL void(handle,handle,str,i32) implemented -
MailToProtocolHandler void(handle,handle,str,i32) implemented -
InetIsOffline bool(u32) implemented https://learn.microsoft.com/en-us/windows/win32/api/intshcut/nf-intshcut-inetisoffline
FileProtocolHandlerA = url.FileProtocolHandler
OpenURLA = url.OpenURL
MailToProtocolHandlerA = url.MailToProtocolHandler
