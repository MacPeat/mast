# snmpapi.dll: the utilities for programs that speak SNMP.
dll snmpapi.dll 0x195200000

module snmp snmp
SnmpUtilOidCpy i32(ptr,ptr) implemented
SnmpUtilOidAppend i32(ptr,ptr) implemented
SnmpUtilOidNCmp i32(ptr,ptr,u32) implemented
SnmpUtilOidCmp i32(ptr,ptr) implemented
SnmpUtilOidFree void(ptr) implemented
SnmpUtilOidToA str(ptr) implemented
SnmpUtilIdsToA str(ptr,u32) implemented
SnmpUtilOctetsCmp i32(ptr,ptr) implemented
SnmpUtilOctetsNCmp i32(ptr,ptr,u32) implemented
SnmpUtilOctetsCpy i32(ptr,ptr) implemented
SnmpUtilOctetsFree void(ptr) implemented
SnmpUtilAsnAnyCpy i32(ptr,ptr) implemented
SnmpUtilAsnAnyFree void(ptr) implemented
SnmpUtilVarBindCpy i32(ptr,ptr) implemented
SnmpUtilVarBindFree void(ptr) implemented
SnmpUtilVarBindListCpy i32(ptr,ptr) implemented
SnmpUtilVarBindListFree void(ptr) implemented
SnmpUtilMemAlloc ptr(u32) implemented
SnmpUtilMemReAlloc ptr(ptr,u32) implemented
SnmpUtilMemFree void(ptr) implemented
SnmpSvcGetUptime u32() partial
# The output for finding mistakes, whose level is SNMP_LOG_SILENT.
SnmpUtilPrintOid void(ptr) partial
SnmpUtilPrintAsnAny void(ptr) partial
SnmpSvcSetLogLevel void(i32) partial
SnmpSvcSetLogType void(i32) partial
SnmpUtilDbgPrint void(i32,str) partial
