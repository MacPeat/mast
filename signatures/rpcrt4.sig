# rpcrt4.dll: UUIDs, string bindings, and what statuses mean.
dll rpcrt4.dll 0x186000000

module uuid rpcdce
UuidCreate i32(ptr) implemented
UuidCreateSequential i32(ptr) implemented
I_UuidCreate i32(ptr) implemented
UuidCreateNil i32(ptr) implemented
UuidIsNil i32(ptr,ptr) implemented
UuidEqual i32(ptr,ptr,ptr) implemented
UuidCompare i32(ptr,ptr,ptr) implemented
UuidHash u16(ptr,ptr) implemented
UuidToStringW i32(ptr,ptr) implemented
UuidToStringA i32(ptr,ptr) implemented
UuidFromStringW i32(wstr,ptr) implemented
UuidFromStringA i32(str,ptr) implemented
RpcStringFreeW i32(ptr) implemented
RpcStringFreeA i32(ptr) implemented
RpcStringBindingComposeW i32(ptr,ptr,ptr,ptr,ptr,ptr) implemented
RpcStringBindingComposeA i32(ptr,ptr,ptr,ptr,ptr,ptr) implemented
RpcStringBindingParseW i32(wstr,ptr,ptr,ptr,ptr,ptr) implemented
RpcStringBindingParseA i32(str,ptr,ptr,ptr,ptr,ptr) implemented
RpcNetworkIsProtseqValidW i32(wstr) implemented
RpcNetworkIsProtseqValidA i32(str) implemented
RpcNetworkInqProtseqsW i32(ptr) implemented
RpcNetworkInqProtseqsA i32(ptr) implemented
RpcProtseqVectorFreeW i32(ptr) implemented
RpcProtseqVectorFreeA i32(ptr) implemented
DceErrorInqTextW i32(u32,ptr) implemented
DceErrorInqTextA i32(u32,ptr) implemented

module rpc rpcdce
RpcBindingFromStringBindingW i32(wstr,ptr) implemented
RpcBindingFromStringBindingA i32(str,ptr) implemented
RpcBindingToStringBindingW i32(handle,ptr) implemented
RpcBindingToStringBindingA i32(handle,ptr) implemented
RpcBindingFree i32(ptr) implemented
RpcBindingCopy i32(handle,ptr) implemented
RpcBindingReset i32(handle) implemented
RpcBindingSetObject i32(handle,ptr) implemented
RpcBindingInqObject i32(handle,ptr) implemented
RpcBindingServerFromClient i32(handle,ptr) implemented
RpcBindingVectorFree i32(ptr) implemented
RpcMgmtSetComTimeout i32(handle,u32) partial
RpcMgmtInqComTimeout i32(handle,ptr) implemented
RpcBindingSetOption i32(handle,u32,ptr) partial
RpcBindingInqOption i32(handle,u32,ptr) partial
RpcBindingSetAuthInfoW i32(handle,ptr,u32,u32,ptr,u32) partial
RpcBindingSetAuthInfoA i32(handle,ptr,u32,u32,ptr,u32) partial
RpcBindingSetAuthInfoExW i32(handle,ptr,u32,u32,ptr,u32,ptr) partial
RpcBindingSetAuthInfoExA i32(handle,ptr,u32,u32,ptr,u32,ptr) partial
RpcBindingInqAuthInfoW i32(handle,ptr,ptr,ptr,ptr,ptr) partial
RpcBindingInqAuthInfoA i32(handle,ptr,ptr,ptr,ptr,ptr) partial
RpcBindingInqAuthClientW i32(handle,ptr,ptr,ptr,ptr,ptr) implemented
RpcBindingInqAuthClientA i32(handle,ptr,ptr,ptr,ptr,ptr) implemented
RpcImpersonateClient i32(handle) implemented
RpcRevertToSelf i32() implemented
RpcRevertToSelfEx i32(handle) implemented
I_RpcBindingInqTransportType i32(handle,ptr) implemented
RpcIfInqId i32(ptr,ptr) implemented
RpcRaiseException void(u32) implemented
RpcExceptionFilter i32(u32) implemented
I_RpcExceptionFilter i32(u32) implemented
I_RpcMapWin32Status i32(i32) implemented
RpcServerRegisterIf i32(ptr,ptr,ptr) implemented
RpcServerRegisterIfEx i32(ptr,ptr,ptr,u32,u32,ptr) partial
RpcServerRegisterIf2 i32(ptr,ptr,ptr,u32,u32,u32,ptr) partial
RpcServerRegisterIf3 i32(ptr,ptr,ptr,u32,u32,u32,ptr,ptr) partial
RpcServerUnregisterIf i32(ptr,ptr,u32) partial
RpcServerUnregisterIfEx i32(ptr,ptr,i32) partial
RpcServerUseProtseqEpW i32(wstr,u32,wstr,ptr) partial
RpcServerUseProtseqEpA i32(str,u32,str,ptr) partial
RpcServerUseProtseqEpExW i32(wstr,u32,wstr,ptr,ptr) partial
RpcServerUseProtseqEpExA i32(str,u32,str,ptr,ptr) partial
RpcServerUseProtseqW i32(wstr,u32,ptr) partial
RpcServerUseProtseqA i32(str,u32,ptr) partial
RpcServerUseAllProtseqs i32(u32,ptr) partial
RpcServerUseProtseqIfW i32(wstr,u32,ptr,ptr) implemented
RpcServerUseProtseqIfA i32(str,u32,ptr,ptr) implemented
RpcServerUseAllProtseqsIf i32(u32,ptr,ptr) partial
RpcServerListen i32(u32,u32,u32) implemented
RpcMgmtWaitServerListen i32() implemented
RpcMgmtStopServerListening i32(handle) partial
RpcMgmtIsServerListening i32(handle) implemented
RpcMgmtEnableIdleCleanup i32() implemented
RpcMgmtSetServerStackSize i32(u32) partial
RpcServerInqBindings i32(ptr) implemented
RpcEpRegisterW i32(ptr,ptr,ptr,ptr) partial
RpcEpRegisterA i32(ptr,ptr,ptr,ptr) partial
RpcEpRegisterNoReplaceW i32(ptr,ptr,ptr,ptr) partial
RpcEpRegisterNoReplaceA i32(ptr,ptr,ptr,ptr) partial
RpcEpUnregister i32(ptr,ptr,ptr) partial
RpcEpResolveBinding i32(handle,ptr) implemented
RpcServerRegisterAuthInfoW i32(ptr,u32,ptr,ptr) partial
RpcServerRegisterAuthInfoA i32(ptr,u32,ptr,ptr) partial
RpcServerInqCallAttributesW i32(handle,ptr) partial
RpcServerInqCallAttributesA i32(handle,ptr) partial
RpcCancelThread i32(handle) partial
RpcCancelThreadEx i32(handle,i32) partial
RpcMgmtSetCancelTimeout i32(i32) implemented
RpcTestCancel i32() implemented
RpcServerTestCancel i32(handle) implemented
I_RpcGetBuffer i32(ptr) implemented
I_RpcFreeBuffer i32(ptr) implemented
I_RpcSendReceive i32(ptr) implemented
RpcSsAllocate ptr(u64) partial
RpcSsFree void(ptr) implemented
RpcSmAllocate ptr(u64,ptr) partial
RpcSmFree i32(ptr) implemented
RpcSsEnableAllocate void() implemented
RpcSsDisableAllocate void() implemented
RpcSmEnableAllocate i32() implemented
RpcSmDisableAllocate i32() implemented
RpcSmDestroyClientContext i32(ptr) implemented
RpcSsDestroyClientContext void(ptr) implemented
RpcSsGetContextBinding i32(handle,ptr) implemented
RpcSsDontSerializeContext void() implemented
RpcSsContextLockExclusive i32(handle,handle) implemented
RpcSsContextLockShared i32(handle,handle) implemented
RpcServerYield void() implemented
I_RpcAllocate ptr(u32) implemented
I_RpcFree void(ptr) implemented
I_RpcGetCurrentCallHandle handle() implemented
RpcServerInqBindingHandle i32(ptr) implemented
RpcServerInqDefaultPrincNameW i32(u32,ptr) implemented
RpcServerInqDefaultPrincNameA i32(u32,ptr) implemented
RpcAsyncInitializeHandle i32(ptr,u32) partial
RpcAsyncGetCallStatus i32(ptr) partial
RpcAsyncCompleteCall i32(ptr,ptr) partial
RpcAsyncAbortCall i32(ptr,u32) partial
RpcAsyncCancelCall i32(ptr,bool) partial
RpcErrorStartEnumeration i32(ptr) implemented
RpcErrorGetNextRecord i32(ptr,ptr,ptr) implemented
RpcErrorEndEnumeration i32(ptr) implemented
RpcErrorResetEnumeration i32(ptr) implemented
RpcErrorGetNumberOfRecords i32(ptr,ptr) implemented
RpcErrorClearInformation void() implemented

module ndr rpcndr
NdrClientCall2 i64(ptr,ptr) partial
NdrClientCall3 i64(ptr,u32,ptr) partial
NdrAsyncClientCall i64(ptr,ptr) partial
NdrServerCall2 void(ptr) partial
NdrServerCallAll void(ptr) partial
NdrAsyncServerCall void(ptr) partial
NdrOleAllocate ptr(u64) implemented
NdrOleFree void(ptr) implemented

module proxy rpcndr
NdrDllGetClassObject i32(ptr,ptr,ptr,ptr,ptr,ptr) implemented
NdrDllCanUnloadNow i32(ptr) implemented
NdrDllRegisterProxy i32(handle,ptr,ptr) implemented
NdrDllUnregisterProxy i32(handle,ptr,ptr) implemented
IUnknown_QueryInterface_Proxy i32(ptr,ptr,ptr) implemented
IUnknown_AddRef_Proxy u32(ptr) implemented
IUnknown_Release_Proxy u32(ptr) implemented
# What a DLL of proxies has in its tables: the methods of its stubs, and those of its proxies that the interpreter calls or that are a base's.
CStdStubBuffer_QueryInterface i32(ptr,ptr,ptr) implemented -
CStdStubBuffer_AddRef i32(ptr) implemented -
CStdStubBuffer_Connect i32(ptr,ptr) implemented -
CStdStubBuffer_Disconnect void(ptr) implemented -
CStdStubBuffer_Invoke i32(ptr,ptr,ptr) implemented -
CStdStubBuffer_IsIIDSupported i32(ptr,ptr) implemented -
CStdStubBuffer_CountRefs i32(ptr) implemented -
CStdStubBuffer_DebugServerQueryInterface i32(ptr,ptr) implemented -
CStdStubBuffer_DebugServerRelease void(ptr,ptr) implemented -
NdrCStdStubBuffer_Release i32(ptr,ptr) implemented -
NdrCStdStubBuffer2_Release i32(ptr,ptr) implemented -
NdrStubCall2 i32(ptr,ptr,ptr,ptr) implemented -
NdrStubCall3 i32(ptr,ptr,ptr,ptr) implemented -
NdrStubForwardingFunction void(ptr,ptr,ptr,ptr) implemented -
ObjectStublessClient3 guest implemented -
ObjectStublessClient4 guest implemented -
ObjectStublessClient5 guest implemented -
ObjectStublessClient6 guest implemented -
ObjectStublessClient7 guest implemented -
ObjectStublessClient8 guest implemented -
ObjectStublessClient9 guest implemented -
ObjectStublessClient10 guest implemented -
ObjectStublessClient11 guest implemented -
ObjectStublessClient12 guest implemented -
ObjectStublessClient13 guest implemented -
ObjectStublessClient14 guest implemented -
ObjectStublessClient15 guest implemented -
ObjectStublessClient16 guest implemented -
ObjectStublessClient17 guest implemented -
ObjectStublessClient18 guest implemented -
ObjectStublessClient19 guest implemented -
ObjectStublessClient20 guest implemented -
ObjectStublessClient21 guest implemented -
ObjectStublessClient22 guest implemented -
ObjectStublessClient23 guest implemented -
ObjectStublessClient24 guest implemented -
ObjectStublessClient25 guest implemented -
ObjectStublessClient26 guest implemented -
ObjectStublessClient27 guest implemented -
ObjectStublessClient28 guest implemented -
ObjectStublessClient29 guest implemented -
ObjectStublessClient30 guest implemented -
ObjectStublessClient31 guest implemented -
ObjectStublessClient32 guest implemented -
NdrProxyForwardingFunction3 guest implemented -
NdrProxyForwardingFunction4 guest implemented -
NdrProxyForwardingFunction5 guest implemented -
NdrProxyForwardingFunction6 guest implemented -
NdrProxyForwardingFunction7 guest implemented -
NdrProxyForwardingFunction8 guest implemented -
NdrProxyForwardingFunction9 guest implemented -
NdrProxyForwardingFunction10 guest implemented -
NdrProxyForwardingFunction11 guest implemented -
NdrProxyForwardingFunction12 guest implemented -
NdrProxyForwardingFunction13 guest implemented -
NdrProxyForwardingFunction14 guest implemented -
NdrProxyForwardingFunction15 guest implemented -
NdrProxyForwardingFunction16 guest implemented -
NdrProxyForwardingFunction17 guest implemented -
NdrProxyForwardingFunction18 guest implemented -
NdrProxyForwardingFunction19 guest implemented -
NdrProxyForwardingFunction20 guest implemented -
NdrProxyForwardingFunction21 guest implemented -
NdrProxyForwardingFunction22 guest implemented -
NdrProxyForwardingFunction23 guest implemented -
NdrProxyForwardingFunction24 guest implemented -
NdrProxyForwardingFunction25 guest implemented -
NdrProxyForwardingFunction26 guest implemented -
NdrProxyForwardingFunction27 guest implemented -
NdrProxyForwardingFunction28 guest implemented -
NdrProxyForwardingFunction29 guest implemented -
NdrProxyForwardingFunction30 guest implemented -
NdrProxyForwardingFunction31 guest implemented -
NdrProxyForwardingFunction32 guest implemented -

# The objects' methods.
same ole32.dll MastObject_QueryInterface MastObject_AddRef MastObject_Release

module rpc
MastRpc_Listen i32(handle) implemented -
MastRpc_Serve i32(handle) implemented -

module proxy
MastPsFactory_CreateProxy i32(ptr,ptr,ptr,ptr,ptr) implemented -
MastPsFactory_CreateStub i32(ptr,ptr,ptr,ptr) implemented -
MastProxy_Connect i32(ptr,ptr) implemented -
MastProxy_Disconnect void(ptr) implemented -
MastProxy_Call i64(ptr) implemented -
MastProxy_Methods guest implemented -
MastProxy_Bases guest implemented -
data MastRpcTables 1536
