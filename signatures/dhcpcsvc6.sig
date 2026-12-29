# dhcpcsvc6.dll: the DHCP client for IPv6. The Mac's doesn't tell its options: ERROR_FILE_NOT_FOUND.
dll dhcpcsvc6.dll 0x194600000

module everyday dhcpv6csdk
Dhcpv6CApiInitialize void(ptr) implemented
Dhcpv6CApiCleanup void() implemented
Dhcpv6RequestParams u32(bool,ptr,wstr,ptr,ptr,ptr,ptr) partial
Dhcpv6RequestPrefix u32(wstr,ptr,ptr,ptr) stub 2 -
Dhcpv6RenewPrefix u32(wstr,ptr,ptr,ptr,u32) stub 2 -
Dhcpv6ReleasePrefix u32(wstr,ptr,ptr) stub 2 -
