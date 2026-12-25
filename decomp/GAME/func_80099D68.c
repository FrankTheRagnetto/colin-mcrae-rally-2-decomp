/* gfx_update_screen_fade - Moves a player's screen fade on by one step and, when it is finished, runs whatever was waiting for the black screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6EC0;
extern s32 D_800DB708[];
extern s32 D_800DB728[];
extern s32 D_800DB748[];
extern s32 D_800DB768[];
extern void (*D_800DB788[])(u8);
extern s32 D_800DB7A8[];
extern u8 D_800DB7C0[];
u8 gfx_is_fading(u8);

void gfx_update_screen_fade(u8 arg0, u8 arg1) {
    if (gfx_is_fading(arg0) && (D_800DB7C0[arg0] == 0 || arg1 == 0)) {
        D_800DB768[arg0] = D_800DB728[arg0];
        D_800DB728[arg0] += D_800D6EC0;
        if (D_800DB768[arg0] < 0 && D_800DB728[arg0] >= 0) {
            D_800DB7A8[arg0] = 0;
            D_800DB708[arg0] = 0;
            return;
        }
        if (D_800DB728[arg0] >= D_800DB748[arg0]) {
            if (D_800DB7A8[arg0] == 3) {
                D_800DB728[arg0] = -D_800DB748[arg0];
                D_800DB768[arg0] = -D_800DB748[arg0];
            } else {
                D_800DB7A8[arg0] = 0;
                D_800DB708[arg0] = 0x10000;
            }
            if (D_800DB788[arg0] != NULL) {
                D_800DB788[arg0](arg0);
            }
        }
    }
}
