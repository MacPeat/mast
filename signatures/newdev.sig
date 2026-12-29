# newdev.dll: the installation of drivers, which Mast has no use for: a driver runs in the kernel of Windows.
dll newdev.dll 0x194200000

module everyday newdev
UpdateDriverForPlugAndPlayDevicesW bool(handle,wstr,wstr,u32,ptr) partial
UpdateDriverForPlugAndPlayDevicesA bool(handle,str,str,u32,ptr) partial
DiInstallDriverW bool(handle,wstr,u32,ptr) partial
DiInstallDriverA bool(handle,str,u32,ptr) partial
DiUninstallDriverW bool(handle,wstr,u32,ptr) partial
DiUninstallDriverA bool(handle,str,u32,ptr) partial
DiInstallDevice bool(handle,ptr,ptr,ptr,u32,ptr) stub 0 50
DiUninstallDevice bool(handle,ptr,ptr,u32,ptr) stub 0 50
# ERROR_NO_MORE_ITEMS: there is no earlier driver. ERROR_CANCELLED: as if the user had closed the window.
DiRollbackDriver bool(ptr,ptr,handle,u32,ptr) stub 0 259
DiShowUpdateDevice bool(handle,ptr,ptr,u32,ptr) stub 0 1223
DiShowUpdateDriver bool(handle,wstr,u32,ptr) stub 0 1223 -
