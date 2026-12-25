/* gfx_get_tyre_mark_color - Gives the colour used for the tyre marks of one wheel of a car. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_800E429C[][4];
s32 *gfx_get_tyre_mark_color(s32 arg0, s32 arg1) { return &D_800E429C[arg0][arg1]; }
