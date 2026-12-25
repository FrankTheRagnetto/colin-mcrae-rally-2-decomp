/* gfx_start_exhaust_flame - Asks for a burst of flame from the first car's exhaust, lasting the given number of steps. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800DEC68[];
extern s32 D_800DED38[];
void gfx_start_exhaust_flame(s32 arg0, s32 arg1) {
    if (arg0 <= 0) {
        D_800DEC68[arg0] = 1;
        D_800DED38[arg0] = arg1;
    }
}
