# icmp.dll: ping, which programs of the time before Windows XP have from here. The functions are iphlpapi.dll's.
dll icmp.dll 0x195400000

IcmpCreateFile = iphlpapi.IcmpCreateFile
IcmpCloseHandle = iphlpapi.IcmpCloseHandle
IcmpSendEcho = iphlpapi.IcmpSendEcho
IcmpSendEcho2 = iphlpapi.IcmpSendEcho2
IcmpParseReplies = iphlpapi.IcmpParseReplies
