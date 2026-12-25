/* gfx_load_picture - Copies a picture and its colours from a loaded file into video memory and, unless told not to, returns a record used later to draw it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
s32 gfx_upload_picture(s32, s32, s32);
s32 gfx_load_picture(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        return 0;
    }
    if (arg1 != 0x400) {
        return gfx_upload_picture(0, arg0, 1);
    }
    return gfx_upload_picture(0, arg0, 0);
}
