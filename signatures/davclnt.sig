# davclnt.dll: the WebDAV client, which has no connection.
dll davclnt.dll 0x195000000

module everyday davclnt
DavGetTheLockOwnerOfTheFile u32(wstr,ptr,ptr) partial
DavInvalidateCache u32(wstr) implemented
DavCancelConnectionsToServer u32(wstr,bool) implemented
DavRegisterAuthCallback u32(ptr,u32) partial
DavUnregisterAuthCallback void(u32) implemented

# The network provider: WN_BAD_NETNAME 67, WN_NOT_CONNECTED 2250, WN_NOT_SUPPORTED 50 and WN_BAD_HANDLE 6.
module everyday npapi
NPGetCaps u32(u32) implemented
NPAddConnection u32(ptr,wstr,wstr) stub 67 -
NPAddConnection3 u32(handle,ptr,wstr,wstr,u32) stub 67 -
NPCancelConnection u32(wstr,bool) stub 2250 -
NPGetConnection u32(wstr,ptr,ptr) stub 2250 -
NPGetUniversalName u32(wstr,u32,ptr,ptr) stub 2250 -
NPOpenEnum u32(u32,u32,u32,ptr,ptr) stub 50 -
NPEnumResource u32(handle,ptr,ptr,ptr) stub 6 -
NPCloseEnum u32(handle) stub 6 -
NPGetUser u32(wstr,ptr,ptr) stub 2250 -
NPGetResourceParent u32(ptr,ptr,ptr) stub 67 -
NPGetResourceInformation u32(ptr,ptr,ptr,ptr) stub 67 -
NPFormatNetworkName u32(wstr,ptr,ptr,u32,u32) stub 50 -
