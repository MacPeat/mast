# msvcirt.dll: the C++ stream classes of <iostream.h>, from before the C++ standard, see runtime/src/streams.rt. The names
# that the compiler gives are forwards to the DLL's own functions.
dll msvcirt.dll 0x196400000

module streams -
init_with ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277352(v=vs.60)
init_new ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277352(v=vs.60)
file_copy ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243813(v=vs.60)
file_of ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243813(v=vs.60)
file_with ptr(ptr,i32,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243813(v=vs.60)
file_new ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243813(v=vs.60)
iofile_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243822(v=vs.60)
iofile_on ptr(ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243822(v=vs.60)
iofile_with ptr(ptr,i32,ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243822(v=vs.60)
iofile_named ptr(ptr,str,i32,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243822(v=vs.60)
iofile_new ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243822(v=vs.60)
ifile_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243833(v=vs.60)
ifile_on ptr(ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243833(v=vs.60)
ifile_with ptr(ptr,i32,ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243833(v=vs.60)
ifile_named ptr(ptr,str,i32,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243833(v=vs.60)
ifile_new ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243833(v=vs.60)
ios_copy ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277331(v=vs.60)
ios_new ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277331(v=vs.60)
ios_with ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277331(v=vs.60)
io_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277348(v=vs.60)
io_new ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277348(v=vs.60)
io_with ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277348(v=vs.60)
in_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277365(v=vs.60)
in_new ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277365(v=vs.60)
in_with ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277365(v=vs.60)
cin_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277375(v=vs.60)
cin_with ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277375(v=vs.60)
cin_new ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277375(v=vs.60)
itext_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277379(v=vs.60)
itext_of ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277379(v=vs.60)
itext_with ptr(ptr,ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277379(v=vs.60)
ofile_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277521(v=vs.60)
ofile_on ptr(ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277521(v=vs.60)
ofile_with ptr(ptr,i32,ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277521(v=vs.60)
ofile_named ptr(ptr,str,i32,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277521(v=vs.60)
ofile_new ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277521(v=vs.60)
out_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277815(v=vs.60)
out_new ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277815(v=vs.60)
out_with ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277815(v=vs.60)
cout_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277823(v=vs.60)
cout_with ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277823(v=vs.60)
cout_new ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277823(v=vs.60)
otext_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277826(v=vs.60)
otext_with ptr(ptr,ptr,i32,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277826(v=vs.60)
otext_new ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277826(v=vs.60)
stdio_copy ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277845(v=vs.60)
stdio_new ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277845(v=vs.60)
iostdio_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277850(v=vs.60)
iostdio_with ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277850(v=vs.60)
buf_with ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277885(v=vs.60)
buf_new ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277885(v=vs.60)
buf_copy ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277885(v=vs.60)
iotext_copy ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277895(v=vs.60)
iotext_with ptr(ptr,ptr,i32,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277895(v=vs.60)
iotext_new ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277895(v=vs.60)
text_copy ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa244665(v=vs.60)
text_sized ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa244665(v=vs.60)
text_given ptr(ptr,ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa244665(v=vs.60)
text_in ptr(ptr,ptr,i32,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa244665(v=vs.60)
text_new ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa244665(v=vs.60)
init_end void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277353(v=vs.60)
file_end void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243817(v=vs.60)
in_end void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277373(v=vs.60)
ios_end void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277346(v=vs.60)
out_end void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277820(v=vs.60)
stdio_end void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277847(v=vs.60)
buf_end void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277890(v=vs.60)
text_end void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa244770(v=vs.60)
init_assign ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277354(v=vs.60)
file_assign ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243818(v=vs.60)
in_assign ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277376(v=vs.60)
ios_assign ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277347(v=vs.60)
in_set ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277376(v=vs.60)
out_assign ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277822(v=vs.60)
out_set ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277822(v=vs.60)
stdio_assign ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277848(v=vs.60)
buf_assign ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277891(v=vs.60)
text_assign ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa244778(v=vs.60)
in_char ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_i16 ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_u16 ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_i32 ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_u32 ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_long ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_f32 ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_f64 ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_long_double ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_do ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
stream_do_ios ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_text ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
in_buffer ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277366(v=vs.60)
out_char ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
out_i16 ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
out_u16 ptr(ptr,u32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
out_i32 ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
out_u32 ptr(ptr,u32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
out_f32 ptr(ptr,f32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
out_f64 ptr(ptr,f64) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
out_do ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
out_buffer ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
out_text ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
out_pointer ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277812(v=vs.60)
ios_not i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277334(v=vs.60)
ios_pointer ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277335(v=vs.60)
iofile_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243828(v=vs.60)
ifile_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243843(v=vs.60)
io_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277349(v=vs.60)
in_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277373(v=vs.60)
cin_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277377(v=vs.60)
itext_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277382(v=vs.60)
ofile_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277699(v=vs.60)
out_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277820(v=vs.60)
cout_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277824(v=vs.60)
otext_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277830(v=vs.60)
iostdio_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277851(v=vs.60)
iotext_over void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277896(v=vs.60)
buf_allocate i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277853(v=vs.60)
file_attach ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243810(v=vs.60)
on_attach void(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243819(v=vs.60)
ios_bad i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277319(v=vs.60)
buf_base ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277854(v=vs.60)
ios_bitalloc i32() implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277321(v=vs.60)
buf_blen i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277855(v=vs.60)
ios_clear void(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277322(v=vs.60)
file_close ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243811(v=vs.60)
on_close void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243820(v=vs.60)
ios_clrlock void(ptr) implemented -
buf_clrlock void(ptr) implemented -
buf_dbp void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277856(v=vs.60)
do_dec ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277314(v=vs.60)
ios_set_delbuf void(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277323(v=vs.60)
ios_delbuf i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277323(v=vs.60)
buf_doallocate i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277857(v=vs.60)
text_doallocate i32(ptr) implemented -
in_eatwhite void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277358(v=vs.60)
buf_eback ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277858(v=vs.60)
buf_ebuf ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277859(v=vs.60)
buf_egptr ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277860(v=vs.60)
do_endl ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277808(v=vs.60)
do_ends ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277809(v=vs.60)
ios_eof i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277324(v=vs.60)
buf_epptr ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277861(v=vs.60)
ios_fail i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277325(v=vs.60)
file_fd i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243812(v=vs.60)
on_fd_of i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243821(v=vs.60)
ios_set_fill i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277326(v=vs.60)
ios_fill i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277326(v=vs.60)
ios_set_flags i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277327(v=vs.60)
ios_flags i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277327(v=vs.60)
do_flush ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277810(v=vs.60)
out_flush ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277811(v=vs.60)
text_freeze void(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa244652(v=vs.60)
buf_gbump void(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277862(v=vs.60)
in_gcount i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277359(v=vs.60)
in_get_until ptr(ptr,ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277360(v=vs.60)
in_get_char ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277360(v=vs.60)
in_get_buffer ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277360(v=vs.60)
in_get_text ptr(ptr,ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277360(v=vs.60)
in_get i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277360(v=vs.60)
in_getdouble i32(ptr,ptr,i32) implemented -
in_getint i32(ptr,ptr) implemented -
in_getline ptr(ptr,ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277361(v=vs.60)
ios_good i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277329(v=vs.60)
buf_gptr ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277863(v=vs.60)
do_hex ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277315(v=vs.60)
in_ignore ptr(ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277362(v=vs.60)
buf_in_avail i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277864(v=vs.60)
ios_init void(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277330(v=vs.60)
in_ipfx i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277363(v=vs.60)
file_is_open i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243814(v=vs.60)
on_is_open i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243823(v=vs.60)
in_isfx void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277364(v=vs.60)
ios_word ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277332(v=vs.60)
ios_lock void(ptr) implemented -
buf_lock void(ptr) implemented -
ios_lockbuf void(ptr) implemented -
ios_lockc void() implemented -
ios_lockptr ptr(ptr) implemented -
buf_lockptr ptr(ptr) implemented -
do_oct ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277316(v=vs.60)
file_open ptr(ptr,str,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243815(v=vs.60)
iofile_open void(ptr,str,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243824(v=vs.60)
ifile_open void(ptr,str,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243835(v=vs.60)
ofile_open void(ptr,str,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa266859(v=vs.60)
out_opfx i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277813(v=vs.60)
out_osfx void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277814(v=vs.60)
buf_out_waiting i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277865(v=vs.60)
file_overflow i32(ptr,i32) implemented -
stdio_overflow i32(ptr,i32) implemented -
text_overflow i32(ptr,i32) implemented -
stdio_pbackfail i32(ptr,i32) implemented -
buf_pbackfail i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277867(v=vs.60)
buf_pbase ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277868(v=vs.60)
buf_pbump void(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277869(v=vs.60)
on_pcount i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277827(v=vs.60)
in_peek i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277367(v=vs.60)
buf_pptr ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277870(v=vs.60)
ios_set_precision i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277336(v=vs.60)
ios_precision i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277336(v=vs.60)
out_put ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277816(v=vs.60)
in_putback ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277368(v=vs.60)
on_rdbuf ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243825(v=vs.60)
ios_rdbuf ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277338(v=vs.60)
ios_rdstate i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277339(v=vs.60)
in_read ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277369(v=vs.60)
buf_sbumpc i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277871(v=vs.60)
in_seekg ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277370(v=vs.60)
in_seekg_from ptr(ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277370(v=vs.60)
file_seekoff i32(ptr,i32,i32,i32) implemented -
stdio_seekoff i32(ptr,i32,i32,i32) implemented -
buf_seekoff i32(ptr,i32,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277872(v=vs.60)
text_seekoff i32(ptr,i32,i32,i32) implemented -
out_seekp ptr(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277817(v=vs.60)
out_seekp_from ptr(ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277817(v=vs.60)
buf_seekpos i32(ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277873(v=vs.60)
buf_setb void(ptr,ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277874(v=vs.60)
file_setbuf ptr(ptr,ptr,i32) implemented -
on_setbuf ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243826(v=vs.60)
buf_setbuf ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277875(v=vs.60)
text_setbuf ptr(ptr,ptr,i32) implemented -
ios_setf i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277340(v=vs.60)
ios_setf_in i32(ptr,i32,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277340(v=vs.60)
buf_setg void(ptr,ptr,ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277876(v=vs.60)
ios_setlock void(ptr) implemented -
buf_setlock void(ptr) implemented -
file_setmode i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243816(v=vs.60)
on_setmode i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa243827(v=vs.60)
buf_setp void(ptr,ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277877(v=vs.60)
stdio_setrwbuf i32(ptr,i32,i32) implemented -
buf_sgetc i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277878(v=vs.60)
buf_sgetn i32(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277879(v=vs.60)
buf_snextc i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277880(v=vs.60)
buf_sputbackc i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277881(v=vs.60)
buf_sputc i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277882(v=vs.60)
buf_sputn i32(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277883(v=vs.60)
stdio_stdiofile ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277846(v=vs.60)
buf_stossc void(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277884(v=vs.60)
on_str ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277381(v=vs.60)
text_str ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa244659(v=vs.60)
file_sync i32(ptr) implemented -
in_sync i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277371(v=vs.60)
stdio_sync i32(ptr) implemented -
buf_sync i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277886(v=vs.60)
text_sync i32(ptr) implemented -
ios_sync_with_stdio void() implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277341(v=vs.60)
in_tellg i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277372(v=vs.60)
out_tellp i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277818(v=vs.60)
ios_set_tie ptr(ptr,ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277342(v=vs.60)
ios_tie ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277342(v=vs.60)
buf_set_unbuffered void(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277887(v=vs.60)
buf_unbuffered i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277887(v=vs.60)
file_underflow i32(ptr) implemented -
stdio_underflow i32(ptr) implemented -
text_underflow i32(ptr) implemented -
ios_unlock void(ptr) implemented -
buf_unlock void(ptr) implemented -
ios_unlockbuf void(ptr) implemented -
ios_unlockc void() implemented -
ios_unsetf i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277343(v=vs.60)
ios_set_width i32(ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277344(v=vs.60)
ios_width i32(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277344(v=vs.60)
out_write ptr(ptr,ptr,i32) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277819(v=vs.60)
out_writepad ptr(ptr,ptr,ptr) implemented -
do_ws ptr(ptr) implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277357(v=vs.60)
ios_xalloc i32() implemented https://learn.microsoft.com/en-us/previous-versions/visualstudio/visual-studio-6.0/aa277345(v=vs.60)
buf_xsgetn i32(ptr,ptr,i32) implemented -
buf_xsputn i32(ptr,ptr,i32) implemented -
_mtlock void(ptr) implemented -
_mtunlock void(ptr) implemented -
buf_delete ptr(ptr,u32) implemented -
file_delete ptr(ptr,u32) implemented -
text_delete ptr(ptr,u32) implemented -
stdio_delete ptr(ptr,u32) implemented -
ios_delete ptr(ptr,u32) implemented -
in_delete ptr(ptr,u32) implemented -
out_delete ptr(ptr,u32) implemented -
io_delete ptr(ptr,u32) implemented -
cin_delete ptr(ptr,u32) implemented -
cout_delete ptr(ptr,u32) implemented -
ifile_delete ptr(ptr,u32) implemented -
ofile_delete ptr(ptr,u32) implemented -
iofile_delete ptr(ptr,u32) implemented -
itext_delete ptr(ptr,u32) implemented -
otext_delete ptr(ptr,u32) implemented -
iotext_delete ptr(ptr,u32) implemented -
iostdio_delete ptr(ptr,u32) implemented -
init_delete ptr(ptr,u32) implemented -
ios_lock_c void(ptr) implemented -
ios_unlock_c void(ptr) implemented -
ios_lockbuf_c void(ptr) implemented -
ios_unlockbuf_c void(ptr) implemented -
ios_setlock_c void(ptr) implemented -
ios_clrlock_c void(ptr) implemented -

??0Iostream_init@@QEAA@AEAVios@@H@Z = msvcirt.init_with
??0Iostream_init@@QEAA@XZ = msvcirt.init_new
??0filebuf@@QEAA@AEBV0@@Z = msvcirt.file_copy
??0filebuf@@QEAA@H@Z = msvcirt.file_of
??0filebuf@@QEAA@HPEADH@Z = msvcirt.file_with
??0filebuf@@QEAA@XZ = msvcirt.file_new
??0fstream@@QEAA@AEBV0@@Z = msvcirt.iofile_copy
??0fstream@@QEAA@H@Z = msvcirt.iofile_on
??0fstream@@QEAA@HPEADH@Z = msvcirt.iofile_with
??0fstream@@QEAA@PEBDHH@Z = msvcirt.iofile_named
??0fstream@@QEAA@XZ = msvcirt.iofile_new
??0ifstream@@QEAA@AEBV0@@Z = msvcirt.ifile_copy
??0ifstream@@QEAA@H@Z = msvcirt.ifile_on
??0ifstream@@QEAA@HPEADH@Z = msvcirt.ifile_with
??0ifstream@@QEAA@PEBDHH@Z = msvcirt.ifile_named
??0ifstream@@QEAA@XZ = msvcirt.ifile_new
??0ios@@IEAA@AEBV0@@Z = msvcirt.ios_copy
??0ios@@IEAA@XZ = msvcirt.ios_new
??0ios@@QEAA@PEAVstreambuf@@@Z = msvcirt.ios_with
??0iostream@@IEAA@AEBV0@@Z = msvcirt.io_copy
??0iostream@@IEAA@XZ = msvcirt.io_new
??0iostream@@QEAA@PEAVstreambuf@@@Z = msvcirt.io_with
??0istream@@IEAA@AEBV0@@Z = msvcirt.in_copy
??0istream@@IEAA@XZ = msvcirt.in_new
??0istream@@QEAA@PEAVstreambuf@@@Z = msvcirt.in_with
??0istream_withassign@@QEAA@AEBV0@@Z = msvcirt.cin_copy
??0istream_withassign@@QEAA@PEAVstreambuf@@@Z = msvcirt.cin_with
??0istream_withassign@@QEAA@XZ = msvcirt.cin_new
??0istrstream@@QEAA@AEBV0@@Z = msvcirt.itext_copy
??0istrstream@@QEAA@PEAD@Z = msvcirt.itext_of
??0istrstream@@QEAA@PEADH@Z = msvcirt.itext_with
??0ofstream@@QEAA@AEBV0@@Z = msvcirt.ofile_copy
??0ofstream@@QEAA@H@Z = msvcirt.ofile_on
??0ofstream@@QEAA@HPEADH@Z = msvcirt.ofile_with
??0ofstream@@QEAA@PEBDHH@Z = msvcirt.ofile_named
??0ofstream@@QEAA@XZ = msvcirt.ofile_new
??0ostream@@IEAA@AEBV0@@Z = msvcirt.out_copy
??0ostream@@IEAA@XZ = msvcirt.out_new
??0ostream@@QEAA@PEAVstreambuf@@@Z = msvcirt.out_with
??0ostream_withassign@@QEAA@AEBV0@@Z = msvcirt.cout_copy
??0ostream_withassign@@QEAA@PEAVstreambuf@@@Z = msvcirt.cout_with
??0ostream_withassign@@QEAA@XZ = msvcirt.cout_new
??0ostrstream@@QEAA@AEBV0@@Z = msvcirt.otext_copy
??0ostrstream@@QEAA@PEADHH@Z = msvcirt.otext_with
??0ostrstream@@QEAA@XZ = msvcirt.otext_new
??0stdiobuf@@QEAA@AEBV0@@Z = msvcirt.stdio_copy
??0stdiobuf@@QEAA@PEAU_iobuf@@@Z = msvcirt.stdio_new
??0stdiostream@@QEAA@AEBV0@@Z = msvcirt.iostdio_copy
??0stdiostream@@QEAA@PEAU_iobuf@@@Z = msvcirt.iostdio_with
??0streambuf@@IEAA@PEADH@Z = msvcirt.buf_with
??0streambuf@@IEAA@XZ = msvcirt.buf_new
??0streambuf@@QEAA@AEBV0@@Z = msvcirt.buf_copy
??0strstream@@QEAA@AEBV0@@Z = msvcirt.iotext_copy
??0strstream@@QEAA@PEADHH@Z = msvcirt.iotext_with
??0strstream@@QEAA@XZ = msvcirt.iotext_new
??0strstreambuf@@QEAA@AEBV0@@Z = msvcirt.text_copy
??0strstreambuf@@QEAA@H@Z = msvcirt.text_sized
??0strstreambuf@@QEAA@P6APEAXJ@ZP6AXPEAX@Z@Z = msvcirt.text_given
??0strstreambuf@@QEAA@PEADH0@Z = msvcirt.text_in
??0strstreambuf@@QEAA@PEAEH0@Z = msvcirt.text_in
??0strstreambuf@@QEAA@XZ = msvcirt.text_new
??1Iostream_init@@QEAA@XZ = msvcirt.init_end
??1filebuf@@UEAA@XZ = msvcirt.file_end
??1fstream@@UEAA@XZ = msvcirt.in_end
??1ifstream@@UEAA@XZ = msvcirt.in_end
??1ios@@UEAA@XZ = msvcirt.ios_end
??1iostream@@UEAA@XZ = msvcirt.in_end
??1istream@@UEAA@XZ = msvcirt.in_end
??1istream_withassign@@UEAA@XZ = msvcirt.in_end
??1istrstream@@UEAA@XZ = msvcirt.in_end
??1ofstream@@UEAA@XZ = msvcirt.out_end
??1ostream@@UEAA@XZ = msvcirt.out_end
??1ostream_withassign@@UEAA@XZ = msvcirt.out_end
??1ostrstream@@UEAA@XZ = msvcirt.out_end
??1stdiobuf@@UEAA@XZ = msvcirt.stdio_end
??1stdiostream@@UEAA@XZ = msvcirt.in_end
??1streambuf@@UEAA@XZ = msvcirt.buf_end
??1strstream@@UEAA@XZ = msvcirt.in_end
??1strstreambuf@@UEAA@XZ = msvcirt.text_end
??4Iostream_init@@QEAAAEAV0@AEBV0@@Z = msvcirt.init_assign
??4filebuf@@QEAAAEAV0@AEBV0@@Z = msvcirt.file_assign
??4fstream@@QEAAAEAV0@AEAV0@@Z = msvcirt.in_assign
??4ifstream@@QEAAAEAV0@AEBV0@@Z = msvcirt.in_assign
??4ios@@IEAAAEAV0@AEBV0@@Z = msvcirt.ios_assign
??4iostream@@IEAAAEAV0@AEAV0@@Z = msvcirt.in_assign
??4iostream@@IEAAAEAV0@PEAVstreambuf@@@Z = msvcirt.in_set
??4istream@@IEAAAEAV0@AEBV0@@Z = msvcirt.in_assign
??4istream@@IEAAAEAV0@PEAVstreambuf@@@Z = msvcirt.in_set
??4istream_withassign@@QEAAAEAV0@AEBV0@@Z = msvcirt.in_assign
??4istream_withassign@@QEAAAEAVistream@@AEBV1@@Z = msvcirt.in_assign
??4istream_withassign@@QEAAAEAVistream@@PEAVstreambuf@@@Z = msvcirt.in_set
??4istrstream@@QEAAAEAV0@AEBV0@@Z = msvcirt.in_assign
??4ofstream@@QEAAAEAV0@AEBV0@@Z = msvcirt.out_assign
??4ostream@@IEAAAEAV0@AEBV0@@Z = msvcirt.out_assign
??4ostream@@IEAAAEAV0@PEAVstreambuf@@@Z = msvcirt.out_set
??4ostream_withassign@@QEAAAEAV0@AEBV0@@Z = msvcirt.out_assign
??4ostream_withassign@@QEAAAEAVostream@@AEBV1@@Z = msvcirt.out_assign
??4ostream_withassign@@QEAAAEAVostream@@PEAVstreambuf@@@Z = msvcirt.out_set
??4ostrstream@@QEAAAEAV0@AEBV0@@Z = msvcirt.out_assign
??4stdiobuf@@QEAAAEAV0@AEBV0@@Z = msvcirt.stdio_assign
??4stdiostream@@QEAAAEAV0@AEAV0@@Z = msvcirt.in_assign
??4streambuf@@QEAAAEAV0@AEBV0@@Z = msvcirt.buf_assign
??4strstream@@QEAAAEAV0@AEAV0@@Z = msvcirt.in_assign
??4strstreambuf@@QEAAAEAV0@AEBV0@@Z = msvcirt.text_assign
??5istream@@QEAAAEAV0@AEAC@Z = msvcirt.in_char
??5istream@@QEAAAEAV0@AEAD@Z = msvcirt.in_char
??5istream@@QEAAAEAV0@AEAE@Z = msvcirt.in_char
??5istream@@QEAAAEAV0@AEAF@Z = msvcirt.in_i16
??5istream@@QEAAAEAV0@AEAG@Z = msvcirt.in_u16
??5istream@@QEAAAEAV0@AEAH@Z = msvcirt.in_i32
??5istream@@QEAAAEAV0@AEAI@Z = msvcirt.in_u32
??5istream@@QEAAAEAV0@AEAJ@Z = msvcirt.in_long
??5istream@@QEAAAEAV0@AEAK@Z = msvcirt.in_u32
??5istream@@QEAAAEAV0@AEAM@Z = msvcirt.in_f32
??5istream@@QEAAAEAV0@AEAN@Z = msvcirt.in_f64
??5istream@@QEAAAEAV0@AEAO@Z = msvcirt.in_long_double
??5istream@@QEAAAEAV0@P6AAEAV0@AEAV0@@Z@Z = msvcirt.in_do
??5istream@@QEAAAEAV0@P6AAEAVios@@AEAV1@@Z@Z = msvcirt.stream_do_ios
??5istream@@QEAAAEAV0@PEAC@Z = msvcirt.in_text
??5istream@@QEAAAEAV0@PEAD@Z = msvcirt.in_text
??5istream@@QEAAAEAV0@PEAE@Z = msvcirt.in_text
??5istream@@QEAAAEAV0@PEAVstreambuf@@@Z = msvcirt.in_buffer
??6ostream@@QEAAAEAV0@C@Z = msvcirt.out_char
??6ostream@@QEAAAEAV0@D@Z = msvcirt.out_char
??6ostream@@QEAAAEAV0@E@Z = msvcirt.out_char
??6ostream@@QEAAAEAV0@F@Z = msvcirt.out_i16
??6ostream@@QEAAAEAV0@G@Z = msvcirt.out_u16
??6ostream@@QEAAAEAV0@H@Z = msvcirt.out_i32
??6ostream@@QEAAAEAV0@I@Z = msvcirt.out_u32
??6ostream@@QEAAAEAV0@J@Z = msvcirt.out_i32
??6ostream@@QEAAAEAV0@K@Z = msvcirt.out_u32
??6ostream@@QEAAAEAV0@M@Z = msvcirt.out_f32
??6ostream@@QEAAAEAV0@N@Z = msvcirt.out_f64
??6ostream@@QEAAAEAV0@O@Z = msvcirt.out_f64
??6ostream@@QEAAAEAV0@P6AAEAV0@AEAV0@@Z@Z = msvcirt.out_do
??6ostream@@QEAAAEAV0@P6AAEAVios@@AEAV1@@Z@Z = msvcirt.stream_do_ios
??6ostream@@QEAAAEAV0@PEAVstreambuf@@@Z = msvcirt.out_buffer
??6ostream@@QEAAAEAV0@PEBC@Z = msvcirt.out_text
??6ostream@@QEAAAEAV0@PEBD@Z = msvcirt.out_text
??6ostream@@QEAAAEAV0@PEBE@Z = msvcirt.out_text
??6ostream@@QEAAAEAV0@PEBX@Z = msvcirt.out_pointer
??7ios@@QEBAHXZ = msvcirt.ios_not
??Bios@@QEBAPEAXXZ = msvcirt.ios_pointer
??_Dfstream@@QEAAXXZ = msvcirt.iofile_over
??_Difstream@@QEAAXXZ = msvcirt.ifile_over
??_Diostream@@QEAAXXZ = msvcirt.io_over
??_Distream@@QEAAXXZ = msvcirt.in_over
??_Distream_withassign@@QEAAXXZ = msvcirt.cin_over
??_Distrstream@@QEAAXXZ = msvcirt.itext_over
??_Dofstream@@QEAAXXZ = msvcirt.ofile_over
??_Dostream@@QEAAXXZ = msvcirt.out_over
??_Dostream_withassign@@QEAAXXZ = msvcirt.cout_over
??_Dostrstream@@QEAAXXZ = msvcirt.otext_over
??_Dstdiostream@@QEAAXXZ = msvcirt.iostdio_over
??_Dstrstream@@QEAAXXZ = msvcirt.iotext_over
?allocate@streambuf@@IEAAHXZ = msvcirt.buf_allocate
?attach@filebuf@@QEAAPEAV1@H@Z = msvcirt.file_attach
?attach@fstream@@QEAAXH@Z = msvcirt.on_attach
?attach@ifstream@@QEAAXH@Z = msvcirt.on_attach
?attach@ofstream@@QEAAXH@Z = msvcirt.on_attach
?bad@ios@@QEBAHXZ = msvcirt.ios_bad
?base@streambuf@@IEBAPEADXZ = msvcirt.buf_base
?bitalloc@ios@@SAJXZ = msvcirt.ios_bitalloc
?blen@streambuf@@IEBAHXZ = msvcirt.buf_blen
?clear@ios@@QEAAXH@Z = msvcirt.ios_clear
?close@filebuf@@QEAAPEAV1@XZ = msvcirt.file_close
?close@fstream@@QEAAXXZ = msvcirt.on_close
?close@ifstream@@QEAAXXZ = msvcirt.on_close
?close@ofstream@@QEAAXXZ = msvcirt.on_close
?clrlock@ios@@QEAAXXZ = msvcirt.ios_clrlock
?clrlock@streambuf@@QEAAXXZ = msvcirt.buf_clrlock
?dbp@streambuf@@QEAAXXZ = msvcirt.buf_dbp
?dec@@YAAEAVios@@AEAV1@@Z = msvcirt.do_dec
?delbuf@ios@@QEAAXH@Z = msvcirt.ios_set_delbuf
?delbuf@ios@@QEBAHXZ = msvcirt.ios_delbuf
?doallocate@streambuf@@MEAAHXZ = msvcirt.buf_doallocate
?doallocate@strstreambuf@@MEAAHXZ = msvcirt.text_doallocate
?eatwhite@istream@@QEAAXXZ = msvcirt.in_eatwhite
?eback@streambuf@@IEBAPEADXZ = msvcirt.buf_eback
?ebuf@streambuf@@IEBAPEADXZ = msvcirt.buf_ebuf
?egptr@streambuf@@IEBAPEADXZ = msvcirt.buf_egptr
?endl@@YAAEAVostream@@AEAV1@@Z = msvcirt.do_endl
?ends@@YAAEAVostream@@AEAV1@@Z = msvcirt.do_ends
?eof@ios@@QEBAHXZ = msvcirt.ios_eof
?epptr@streambuf@@IEBAPEADXZ = msvcirt.buf_epptr
?fail@ios@@QEBAHXZ = msvcirt.ios_fail
?fd@filebuf@@QEBAHXZ = msvcirt.file_fd
?fd@fstream@@QEBAHXZ = msvcirt.on_fd_of
?fd@ifstream@@QEBAHXZ = msvcirt.on_fd_of
?fd@ofstream@@QEBAHXZ = msvcirt.on_fd_of
?fill@ios@@QEAADD@Z = msvcirt.ios_set_fill
?fill@ios@@QEBADXZ = msvcirt.ios_fill
?flags@ios@@QEAAJJ@Z = msvcirt.ios_set_flags
?flags@ios@@QEBAJXZ = msvcirt.ios_flags
?flush@@YAAEAVostream@@AEAV1@@Z = msvcirt.do_flush
?flush@ostream@@QEAAAEAV1@XZ = msvcirt.out_flush
?freeze@strstreambuf@@QEAAXH@Z = msvcirt.text_freeze
?gbump@streambuf@@IEAAXH@Z = msvcirt.buf_gbump
?gcount@istream@@QEBAHXZ = msvcirt.in_gcount
?get@istream@@IEAAAEAV1@PEADHH@Z = msvcirt.in_get_until
?get@istream@@QEAAAEAV1@AEAC@Z = msvcirt.in_get_char
?get@istream@@QEAAAEAV1@AEAD@Z = msvcirt.in_get_char
?get@istream@@QEAAAEAV1@AEAE@Z = msvcirt.in_get_char
?get@istream@@QEAAAEAV1@AEAVstreambuf@@D@Z = msvcirt.in_get_buffer
?get@istream@@QEAAAEAV1@PEACHD@Z = msvcirt.in_get_text
?get@istream@@QEAAAEAV1@PEADHD@Z = msvcirt.in_get_text
?get@istream@@QEAAAEAV1@PEAEHD@Z = msvcirt.in_get_text
?get@istream@@QEAAHXZ = msvcirt.in_get
?getdouble@istream@@AEAAHPEADH@Z = msvcirt.in_getdouble
?getint@istream@@AEAAHPEAD@Z = msvcirt.in_getint
?getline@istream@@QEAAAEAV1@PEACHD@Z = msvcirt.in_getline
?getline@istream@@QEAAAEAV1@PEADHD@Z = msvcirt.in_getline
?getline@istream@@QEAAAEAV1@PEAEHD@Z = msvcirt.in_getline
?good@ios@@QEBAHXZ = msvcirt.ios_good
?gptr@streambuf@@IEBAPEADXZ = msvcirt.buf_gptr
?hex@@YAAEAVios@@AEAV1@@Z = msvcirt.do_hex
?ignore@istream@@QEAAAEAV1@HH@Z = msvcirt.in_ignore
?in_avail@streambuf@@QEBAHXZ = msvcirt.buf_in_avail
?init@ios@@IEAAXPEAVstreambuf@@@Z = msvcirt.ios_init
?ipfx@istream@@QEAAHH@Z = msvcirt.in_ipfx
?is_open@filebuf@@QEBAHXZ = msvcirt.file_is_open
?is_open@fstream@@QEBAHXZ = msvcirt.on_is_open
?is_open@ifstream@@QEBAHXZ = msvcirt.on_is_open
?is_open@ofstream@@QEBAHXZ = msvcirt.on_is_open
?isfx@istream@@QEAAXXZ = msvcirt.in_isfx
?iword@ios@@QEBAAEAJH@Z = msvcirt.ios_word
?lock@ios@@QEAAXXZ = msvcirt.ios_lock
?lock@streambuf@@QEAAXXZ = msvcirt.buf_lock
?lockbuf@ios@@QEAAXXZ = msvcirt.ios_lockbuf
?lockc@ios@@KAXXZ = msvcirt.ios_lockc
?lockptr@ios@@IEAAPEAU_CRT_CRITICAL_SECTION@@XZ = msvcirt.ios_lockptr
?lockptr@streambuf@@IEAAPEAU_CRT_CRITICAL_SECTION@@XZ = msvcirt.buf_lockptr
?oct@@YAAEAVios@@AEAV1@@Z = msvcirt.do_oct
?open@filebuf@@QEAAPEAV1@PEBDHH@Z = msvcirt.file_open
?open@fstream@@QEAAXPEBDHH@Z = msvcirt.iofile_open
?open@ifstream@@QEAAXPEBDHH@Z = msvcirt.ifile_open
?open@ofstream@@QEAAXPEBDHH@Z = msvcirt.ofile_open
?opfx@ostream@@QEAAHXZ = msvcirt.out_opfx
?osfx@ostream@@QEAAXXZ = msvcirt.out_osfx
?out_waiting@streambuf@@QEBAHXZ = msvcirt.buf_out_waiting
?overflow@filebuf@@UEAAHH@Z = msvcirt.file_overflow
?overflow@stdiobuf@@UEAAHH@Z = msvcirt.stdio_overflow
?overflow@strstreambuf@@UEAAHH@Z = msvcirt.text_overflow
?pbackfail@stdiobuf@@UEAAHH@Z = msvcirt.stdio_pbackfail
?pbackfail@streambuf@@UEAAHH@Z = msvcirt.buf_pbackfail
?pbase@streambuf@@IEBAPEADXZ = msvcirt.buf_pbase
?pbump@streambuf@@IEAAXH@Z = msvcirt.buf_pbump
?pcount@ostrstream@@QEBAHXZ = msvcirt.on_pcount
?pcount@strstream@@QEBAHXZ = msvcirt.on_pcount
?peek@istream@@QEAAHXZ = msvcirt.in_peek
?pptr@streambuf@@IEBAPEADXZ = msvcirt.buf_pptr
?precision@ios@@QEAAHH@Z = msvcirt.ios_set_precision
?precision@ios@@QEBAHXZ = msvcirt.ios_precision
?put@ostream@@QEAAAEAV1@C@Z = msvcirt.out_put
?put@ostream@@QEAAAEAV1@D@Z = msvcirt.out_put
?put@ostream@@QEAAAEAV1@E@Z = msvcirt.out_put
?putback@istream@@QEAAAEAV1@D@Z = msvcirt.in_putback
?pword@ios@@QEBAAEAPEAXH@Z = msvcirt.ios_word
?rdbuf@fstream@@QEBAPEAVfilebuf@@XZ = msvcirt.on_rdbuf
?rdbuf@ifstream@@QEBAPEAVfilebuf@@XZ = msvcirt.on_rdbuf
?rdbuf@ios@@QEBAPEAVstreambuf@@XZ = msvcirt.ios_rdbuf
?rdbuf@istrstream@@QEBAPEAVstrstreambuf@@XZ = msvcirt.on_rdbuf
?rdbuf@ofstream@@QEBAPEAVfilebuf@@XZ = msvcirt.on_rdbuf
?rdbuf@ostrstream@@QEBAPEAVstrstreambuf@@XZ = msvcirt.on_rdbuf
?rdbuf@stdiostream@@QEBAPEAVstdiobuf@@XZ = msvcirt.on_rdbuf
?rdbuf@strstream@@QEBAPEAVstrstreambuf@@XZ = msvcirt.on_rdbuf
?rdstate@ios@@QEBAHXZ = msvcirt.ios_rdstate
?read@istream@@QEAAAEAV1@PEACH@Z = msvcirt.in_read
?read@istream@@QEAAAEAV1@PEADH@Z = msvcirt.in_read
?read@istream@@QEAAAEAV1@PEAEH@Z = msvcirt.in_read
?sbumpc@streambuf@@QEAAHXZ = msvcirt.buf_sbumpc
?seekg@istream@@QEAAAEAV1@J@Z = msvcirt.in_seekg
?seekg@istream@@QEAAAEAV1@JW4seek_dir@ios@@@Z = msvcirt.in_seekg_from
?seekoff@filebuf@@UEAAJJW4seek_dir@ios@@H@Z = msvcirt.file_seekoff
?seekoff@stdiobuf@@UEAAJJW4seek_dir@ios@@H@Z = msvcirt.stdio_seekoff
?seekoff@streambuf@@UEAAJJW4seek_dir@ios@@H@Z = msvcirt.buf_seekoff
?seekoff@strstreambuf@@UEAAJJW4seek_dir@ios@@H@Z = msvcirt.text_seekoff
?seekp@ostream@@QEAAAEAV1@J@Z = msvcirt.out_seekp
?seekp@ostream@@QEAAAEAV1@JW4seek_dir@ios@@@Z = msvcirt.out_seekp_from
?seekpos@streambuf@@UEAAJJH@Z = msvcirt.buf_seekpos
?setb@streambuf@@IEAAXPEAD0H@Z = msvcirt.buf_setb
?setbuf@filebuf@@UEAAPEAVstreambuf@@PEADH@Z = msvcirt.file_setbuf
?setbuf@fstream@@QEAAPEAVstreambuf@@PEADH@Z = msvcirt.on_setbuf
?setbuf@ifstream@@QEAAPEAVstreambuf@@PEADH@Z = msvcirt.on_setbuf
?setbuf@ofstream@@QEAAPEAVstreambuf@@PEADH@Z = msvcirt.on_setbuf
?setbuf@streambuf@@UEAAPEAV1@PEADH@Z = msvcirt.buf_setbuf
?setbuf@strstreambuf@@UEAAPEAVstreambuf@@PEADH@Z = msvcirt.text_setbuf
?setf@ios@@QEAAJJ@Z = msvcirt.ios_setf
?setf@ios@@QEAAJJJ@Z = msvcirt.ios_setf_in
?setg@streambuf@@IEAAXPEAD00@Z = msvcirt.buf_setg
?setlock@ios@@QEAAXXZ = msvcirt.ios_setlock
?setlock@streambuf@@QEAAXXZ = msvcirt.buf_setlock
?setmode@filebuf@@QEAAHH@Z = msvcirt.file_setmode
?setmode@fstream@@QEAAHH@Z = msvcirt.on_setmode
?setmode@ifstream@@QEAAHH@Z = msvcirt.on_setmode
?setmode@ofstream@@QEAAHH@Z = msvcirt.on_setmode
?setp@streambuf@@IEAAXPEAD0@Z = msvcirt.buf_setp
?setrwbuf@stdiobuf@@QEAAHHH@Z = msvcirt.stdio_setrwbuf
?sgetc@streambuf@@QEAAHXZ = msvcirt.buf_sgetc
?sgetn@streambuf@@QEAAHPEADH@Z = msvcirt.buf_sgetn
?snextc@streambuf@@QEAAHXZ = msvcirt.buf_snextc
?sputbackc@streambuf@@QEAAHD@Z = msvcirt.buf_sputbackc
?sputc@streambuf@@QEAAHH@Z = msvcirt.buf_sputc
?sputn@streambuf@@QEAAHPEBDH@Z = msvcirt.buf_sputn
?stdiofile@stdiobuf@@QEAAPEAU_iobuf@@XZ = msvcirt.stdio_stdiofile
?stossc@streambuf@@QEAAXXZ = msvcirt.buf_stossc
?str@istrstream@@QEAAPEADXZ = msvcirt.on_str
?str@ostrstream@@QEAAPEADXZ = msvcirt.on_str
?str@strstream@@QEAAPEADXZ = msvcirt.on_str
?str@strstreambuf@@QEAAPEADXZ = msvcirt.text_str
?sync@filebuf@@UEAAHXZ = msvcirt.file_sync
?sync@istream@@QEAAHXZ = msvcirt.in_sync
?sync@stdiobuf@@UEAAHXZ = msvcirt.stdio_sync
?sync@streambuf@@UEAAHXZ = msvcirt.buf_sync
?sync@strstreambuf@@UEAAHXZ = msvcirt.text_sync
?sync_with_stdio@ios@@SAXXZ = msvcirt.ios_sync_with_stdio
?tellg@istream@@QEAAJXZ = msvcirt.in_tellg
?tellp@ostream@@QEAAJXZ = msvcirt.out_tellp
?tie@ios@@QEAAPEAVostream@@PEAV2@@Z = msvcirt.ios_set_tie
?tie@ios@@QEBAPEAVostream@@XZ = msvcirt.ios_tie
?unbuffered@streambuf@@IEAAXH@Z = msvcirt.buf_set_unbuffered
?unbuffered@streambuf@@IEBAHXZ = msvcirt.buf_unbuffered
?underflow@filebuf@@UEAAHXZ = msvcirt.file_underflow
?underflow@stdiobuf@@UEAAHXZ = msvcirt.stdio_underflow
?underflow@strstreambuf@@UEAAHXZ = msvcirt.text_underflow
?unlock@ios@@QEAAXXZ = msvcirt.ios_unlock
?unlock@streambuf@@QEAAXXZ = msvcirt.buf_unlock
?unlockbuf@ios@@QEAAXXZ = msvcirt.ios_unlockbuf
?unlockc@ios@@KAXXZ = msvcirt.ios_unlockc
?unsetf@ios@@QEAAJJ@Z = msvcirt.ios_unsetf
?width@ios@@QEAAHH@Z = msvcirt.ios_set_width
?width@ios@@QEBAHXZ = msvcirt.ios_width
?write@ostream@@QEAAAEAV1@PEBCH@Z = msvcirt.out_write
?write@ostream@@QEAAAEAV1@PEBDH@Z = msvcirt.out_write
?write@ostream@@QEAAAEAV1@PEBEH@Z = msvcirt.out_write
?writepad@ostream@@AEAAAEAV1@PEBD0@Z = msvcirt.out_writepad
?ws@@YAAEAVistream@@AEAV1@@Z = msvcirt.do_ws
?xalloc@ios@@SAHXZ = msvcirt.ios_xalloc
?xsgetn@streambuf@@UEAAHPEADH@Z = msvcirt.buf_xsgetn
?xsputn@streambuf@@UEAAHPEBDH@Z = msvcirt.buf_xsputn
??_Estreambuf@@UEAAPEAXI@Z = msvcirt.buf_delete
??_Gstreambuf@@UEAAPEAXI@Z = msvcirt.buf_delete
??_Efilebuf@@UEAAPEAXI@Z = msvcirt.file_delete
??_Gfilebuf@@UEAAPEAXI@Z = msvcirt.file_delete
??_Estrstreambuf@@UEAAPEAXI@Z = msvcirt.text_delete
??_Gstrstreambuf@@UEAAPEAXI@Z = msvcirt.text_delete
??_Estdiobuf@@UEAAPEAXI@Z = msvcirt.stdio_delete
??_Gstdiobuf@@UEAAPEAXI@Z = msvcirt.stdio_delete
??_Eios@@UEAAPEAXI@Z = msvcirt.ios_delete
??_Gios@@UEAAPEAXI@Z = msvcirt.ios_delete
??_Eistream@@UEAAPEAXI@Z = msvcirt.in_delete
??_Gistream@@UEAAPEAXI@Z = msvcirt.in_delete
??_Eostream@@UEAAPEAXI@Z = msvcirt.out_delete
??_Gostream@@UEAAPEAXI@Z = msvcirt.out_delete
??_Eiostream@@UEAAPEAXI@Z = msvcirt.io_delete
??_Giostream@@UEAAPEAXI@Z = msvcirt.io_delete
??_Eistream_withassign@@UEAAPEAXI@Z = msvcirt.cin_delete
??_Gistream_withassign@@UEAAPEAXI@Z = msvcirt.cin_delete
??_Eostream_withassign@@UEAAPEAXI@Z = msvcirt.cout_delete
??_Gostream_withassign@@UEAAPEAXI@Z = msvcirt.cout_delete
??_Eifstream@@UEAAPEAXI@Z = msvcirt.ifile_delete
??_Gifstream@@UEAAPEAXI@Z = msvcirt.ifile_delete
??_Eofstream@@UEAAPEAXI@Z = msvcirt.ofile_delete
??_Gofstream@@UEAAPEAXI@Z = msvcirt.ofile_delete
??_Efstream@@UEAAPEAXI@Z = msvcirt.iofile_delete
??_Gfstream@@UEAAPEAXI@Z = msvcirt.iofile_delete
??_Eistrstream@@UEAAPEAXI@Z = msvcirt.itext_delete
??_Gistrstream@@UEAAPEAXI@Z = msvcirt.itext_delete
??_Eostrstream@@UEAAPEAXI@Z = msvcirt.otext_delete
??_Gostrstream@@UEAAPEAXI@Z = msvcirt.otext_delete
??_Estrstream@@UEAAPEAXI@Z = msvcirt.iotext_delete
??_Gstrstream@@UEAAPEAXI@Z = msvcirt.iotext_delete
??_Estdiostream@@UEAAPEAXI@Z = msvcirt.iostdio_delete
??_Gstdiostream@@UEAAPEAXI@Z = msvcirt.iostdio_delete
??_EIostream_init@@QEAAPEAXI@Z = msvcirt.init_delete
??_GIostream_init@@QEAAPEAXI@Z = msvcirt.init_delete

# The two classes of exceptions are those of msvcrt.dll.
??0exception@@QEAA@AEBQEBD@Z = msvcrt.??0exception@@QEAA@AEBQEBD@Z
??0exception@@QEAA@AEBV0@@Z = msvcrt.??0exception@@QEAA@AEBV0@@Z
??0exception@@QEAA@XZ = msvcrt.??0exception@@QEAA@XZ
??0logic_error@@QEAA@AEBQEBD@Z = msvcrt.??0logic_error@@QEAA@AEBQEBD@Z
??0logic_error@@QEAA@AEBV0@@Z = msvcrt.??0logic_error@@QEAA@AEBV0@@Z
??1exception@@UEAA@XZ = msvcrt.??1exception@@UEAA@XZ
??1logic_error@@UEAA@XZ = msvcrt.??1logic_error@@UEAA@XZ
??4exception@@QEAAAEAV0@AEBV0@@Z = msvcrt.??4exception@@QEAAAEAV0@AEBV0@@Z
??4logic_error@@QEAAAEAV0@AEBV0@@Z = msvcrt.??4logic_error@@QEAAAEAV0@AEBV0@@Z
?what@exception@@UEBAPEBDXZ = msvcrt.?what@exception@@UEBAPEBDXZ
??_Eexception@@UEAAPEAXI@Z = msvcrt.??_Eexception@@UEAAPEAXI@Z
??_Gexception@@UEAAPEAXI@Z = msvcrt.??_Gexception@@UEAAPEAXI@Z
??_Elogic_error@@UEAAPEAXI@Z = msvcrt.??_Elogic_error@@UEAAPEAXI@Z
??_Glogic_error@@UEAAPEAXI@Z = msvcrt.??_Glogic_error@@UEAAPEAXI@Z

# What the classes keep. The runtime fills the vftables and vbtables as the DLL starts.
data MastStreamBuffers 768 16
data ??_7exception@@6B@ 16 8
data ??_7filebuf@@6B@ 88 8
data ??_7fstream@@6B@ 8 8
data ??_7ifstream@@6B@ 8 8
data ??_7ios@@6B@ 8 8
data ??_7iostream@@6B@ 8 8
data ??_7istream@@6B@ 8 8
data ??_7istream_withassign@@6B@ 8 8
data ??_7istrstream@@6B@ 8 8
data ??_7logic_error@@6B@ 16 8
data ??_7ofstream@@6B@ 8 8
data ??_7ostream@@6B@ 8 8
data ??_7ostream_withassign@@6B@ 8 8
data ??_7ostrstream@@6B@ 8 8
data ??_7stdiobuf@@6B@ 88 8
data ??_7stdiostream@@6B@ 8 8
data ??_7streambuf@@6B@ 88 8
data ??_7strstream@@6B@ 8 8
data ??_7strstreambuf@@6B@ 88 8
data ??_8fstream@@7Bistream@@@ 8 8
data ??_8fstream@@7Bostream@@@ 8 8
data ??_8ifstream@@7B@ 8 8
data ??_8iostream@@7Bistream@@@ 8 8
data ??_8iostream@@7Bostream@@@ 8 8
data ??_8istream@@7B@ 8 8
data ??_8istream_withassign@@7B@ 8 8
data ??_8istrstream@@7B@ 8 8
data ??_8ofstream@@7B@ 8 8
data ??_8ostream@@7B@ 8 8
data ??_8ostream_withassign@@7B@ 8 8
data ??_8ostrstream@@7B@ 8 8
data ??_8stdiostream@@7Bistream@@@ 8 8
data ??_8stdiostream@@7Bostream@@@ 8 8
data ??_8strstream@@7Bistream@@@ 8 8
data ??_8strstream@@7Bostream@@@ 8 8
data ?adjustfield@ios@@2JB 8 8
data ?basefield@ios@@2JB 8 8
data ?binary@filebuf@@2HB 8 8
data ?cerr@@3Vostream_withassign@@A 128 8
data ?cin@@3Vistream_withassign@@A 128 8
data ?clog@@3Vostream_withassign@@A 128 8
data ?cout@@3Vostream_withassign@@A 128 8
data ?fLockcInit@ios@@0HA 8 8
data ?floatfield@ios@@2JB 8 8
data ?openprot@filebuf@@2HB 8 8
data ?sh_none@filebuf@@2HB 8 8
data ?sh_read@filebuf@@2HB 8 8
data ?sh_write@filebuf@@2HB 8 8
data ?sunk_with_stdio@ios@@0HA 8 8
data ?text@filebuf@@2HB 8 8
data ?x_curindex@ios@@0HA 8 8
data ?x_lockc@ios@@0U_CRT_CRITICAL_SECTION@@A 40 8
data ?x_maxbit@ios@@0JA 8 8
data ?x_statebuf@ios@@0PAJA 64 8
data __dummy_export 8 8
