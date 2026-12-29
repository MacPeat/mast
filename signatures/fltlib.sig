# fltlib.dll: the filter manager's side for programs. There are no minifilter drivers.
dll fltlib.dll 0x194800000

module everyday fltuser
# ERROR_FLT_FILTER_NOT_FOUND 0x801F0013, ERROR_FLT_INSTANCE_NOT_FOUND 0x801F0015, and E_HANDLE for the handles that none has.
FilterLoad i32(wstr) stub 0x80070002 -
FilterUnload i32(wstr) stub 0x801F0013 -
FilterCreate i32(wstr,ptr) stub 0x801F0013 -
FilterClose i32(handle) stub 0x80070006 -
FilterInstanceCreate i32(wstr,wstr,wstr,ptr) stub 0x801F0015 -
FilterInstanceClose i32(handle) stub 0x80070006 -
FilterAttach i32(wstr,wstr,wstr,u32,ptr) stub 0x801F0013 -
FilterAttachAtAltitude i32(wstr,wstr,wstr,wstr,u32,ptr) stub 0x801F0013 -
FilterDetach i32(wstr,wstr,wstr) stub 0x801F0013 -
FilterFindFirst i32(u32,ptr,u32,ptr,ptr) implemented
FilterFindNext i32(handle,u32,ptr,u32,ptr) stub 0x80070006 -
FilterFindClose i32(handle) stub 0x80070006 -
FilterVolumeFindFirst i32(u32,ptr,u32,ptr,ptr) implemented
FilterVolumeFindNext i32(handle,u32,ptr,u32,ptr) stub 0x80070006 -
FilterVolumeFindClose i32(handle) stub 0x80070006 -
FilterInstanceFindFirst i32(wstr,u32,ptr,u32,ptr,ptr) implemented
FilterInstanceFindNext i32(handle,u32,ptr,u32,ptr) stub 0x80070006 -
FilterInstanceFindClose i32(handle) stub 0x80070006 -
FilterVolumeInstanceFindFirst i32(wstr,u32,ptr,u32,ptr,ptr) implemented
FilterVolumeInstanceFindNext i32(handle,u32,ptr,u32,ptr) stub 0x80070006 -
FilterVolumeInstanceFindClose i32(handle) stub 0x80070006 -
FilterGetInformation i32(handle,u32,ptr,u32,ptr) stub 0x80070006 -
FilterInstanceGetInformation i32(handle,u32,ptr,u32,ptr) stub 0x80070006 -
FilterConnectCommunicationPort i32(wstr,u32,ptr,u16,ptr,ptr) implemented
FilterSendMessage i32(handle,ptr,u32,ptr,u32,ptr) stub 0x80070006 -
FilterGetMessage i32(handle,ptr,u32,ptr) stub 0x80070006 -
FilterReplyMessage i32(handle,ptr,u32) stub 0x80070006 -
FilterGetDosName i32(wstr,ptr,u32) partial
