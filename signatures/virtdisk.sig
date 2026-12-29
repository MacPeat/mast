# virtdisk.dll: virtual disks. Mast attaches none, and has no provider that reads their images.
dll virtdisk.dll 0x194A00000

module everyday virtdisk
OpenVirtualDisk u32(ptr,wstr,u32,u32,ptr,ptr) partial
CreateVirtualDisk u32(ptr,wstr,u32,ptr,u32,u32,ptr,ptr,ptr) partial
GetAllAttachedVirtualDiskPhysicalPaths u32(ptr,ptr) implemented https://learn.microsoft.com/en-us/windows/win32/api/virtdisk/
GetStorageDependencyInformation u32(handle,u32,u32,ptr,ptr) stub 0xC03A0015 -
# No handle is one of a virtual disk: ERROR_INVALID_HANDLE.
AttachVirtualDisk u32(handle,ptr,u32,u32,ptr,ptr) stub 6 -
DetachVirtualDisk u32(handle,u32,u32) stub 6 -
GetVirtualDiskPhysicalPath u32(handle,ptr,ptr) stub 6 -
GetVirtualDiskInformation u32(handle,ptr,ptr,ptr) stub 6 -
SetVirtualDiskInformation u32(handle,ptr) stub 6 -
EnumerateVirtualDiskMetadata u32(handle,ptr,ptr) stub 6 -
GetVirtualDiskMetadata u32(handle,ptr,ptr,ptr) stub 6 -
SetVirtualDiskMetadata u32(handle,ptr,u32,ptr) stub 6 -
DeleteVirtualDiskMetadata u32(handle,ptr) stub 6 -
GetVirtualDiskOperationProgress u32(handle,ptr,ptr) stub 6 -
CompactVirtualDisk u32(handle,u32,ptr,ptr) stub 6 -
MergeVirtualDisk u32(handle,u32,ptr,ptr) stub 6 -
ExpandVirtualDisk u32(handle,u32,ptr,ptr) stub 6 -
ResizeVirtualDisk u32(handle,u32,ptr,ptr) stub 6 -
MirrorVirtualDisk u32(handle,u32,ptr,ptr) stub 6 -
BreakMirrorVirtualDisk u32(handle) stub 6 -
AddVirtualDiskParent u32(handle,wstr) stub 6 -
QueryChangesVirtualDisk u32(handle,wstr,u64,u64,u32,ptr,ptr,ptr) stub 6 -
TakeSnapshotVhdSet u32(handle,ptr,u32) stub 6 -
DeleteSnapshotVhdSet u32(handle,ptr,u32) stub 6 -
ModifyVhdSet u32(handle,ptr,u32) stub 6 -
ApplySnapshotVhdSet u32(handle,ptr,u32) stub 6 -
RawSCSIVirtualDisk u32(handle,ptr,u32,ptr) stub 6 -
ForkVirtualDisk u32(handle,u32,ptr,ptr) stub 6 -
CompleteForkVirtualDisk u32(handle) stub 6 -
