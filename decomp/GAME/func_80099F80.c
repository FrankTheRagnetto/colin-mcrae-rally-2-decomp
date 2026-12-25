/* gfx_start_screen_fade - Starts a fade on one player's screen (to black, from black, or both), unless one is already running. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_800DB6E8[];
extern s32 D_800DB708[];
extern s32 D_800DB728[];
extern s32 D_800DB748[];
extern void (*D_800DB788[])(u8);
extern s32 D_800DB7A8[];
extern u8 D_800DB7C0[];
u8 gfx_is_fading(u8);

void gfx_start_screen_fade(u8 arg0, s32 arg1, void (*arg2)(u8), s32 arg3, s32 arg4, u8 arg5) {
    s32 *p;

    if (!gfx_is_fading(arg0)) {
        D_800DB748[arg0] = arg1;
        p = &D_800DB728[arg0];
        if (arg3 == 2) {
            *p = -arg1;
        } else {
            *p = 0;
        }
        D_800DB788[arg0] = arg2;
        D_800DB7A8[arg0] = arg3;
        if (arg3 == 0 || arg3 == 2) {
            if (D_800DB788[arg0] != NULL) {
                D_800DB788[arg0](arg0);
            }
        }
        if (arg3 == 0) {
            D_800DB708[arg0] = 0;
        }
        D_800DB6E8[arg0] = arg4;
        D_800DB7C0[arg0] = arg5;
    }
}
