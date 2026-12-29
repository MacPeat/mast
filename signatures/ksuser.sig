# ksuser.dll: the pins, clocks and allocators of kernel streaming. No filter of it is there, so no handle is one of a filter.
dll ksuser.dll 0x194000000

module everyday ks
KsCreateAllocator u32(handle,ptr,ptr) stub 6 - https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ks/nf-ks-kscreateallocator
KsCreateClock u32(handle,ptr,ptr) stub 6 - https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ks/nf-ks-kscreateclock
KsCreatePin u32(handle,ptr,u32,ptr) stub 6 - https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ks/nf-ks-kscreatepin
KsCreateTopologyNode u32(handle,ptr,u32,ptr) stub 6 - https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ks/nf-ks-kscreatetopologynode
KsCreateAllocator2 i32(handle,ptr,ptr) stub 0x80070006 - https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ks/nf-ks-kscreateallocator2
KsCreateClock2 i32(handle,ptr,ptr) stub 0x80070006 - https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ks/nf-ks-kscreateclock2
KsCreatePin2 i32(handle,ptr,u32,ptr) stub 0x80070006 - https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ks/nf-ks-kscreatepin2
KsCreateTopologyNode2 i32(handle,ptr,u32,ptr) stub 0x80070006 - https://learn.microsoft.com/en-us/windows-hardware/drivers/ddi/ks/nf-ks-kscreatetopologynode2
