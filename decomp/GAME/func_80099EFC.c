/* gfx_reset_screen_fades - Cancels every screen fade, so the race starts with a clear picture. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_800DB708[];
extern s32 D_800DB7A8[];
extern u8 D_800DB7C0[];

void gfx_reset_screen_fades(void) {
    s32 i;
    for (i = 0; i < 6; i++) {
        D_800DB7A8[i] = 0;
        D_800DB708[i] = 0;
        D_800DB7C0[i] = 0;
    }
}
