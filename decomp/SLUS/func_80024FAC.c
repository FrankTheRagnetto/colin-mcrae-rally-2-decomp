/* gfx_redisplay_last_frame - Shows the last prepared picture again without starting a new one, keeping the same pace as normal frames. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { RECT disp; RECT screen; u8 isinter, isrgb24, pad0, pad1; } DISPENV;
typedef struct { u8 pad[0x5C]; } DRAWENV;
typedef struct { DRAWENV draw; DISPENV disp; s32 unk70, unk74; s32 ot[0x800]; s32 unk2078; } Buf;
typedef struct { u16 unk0; u16 cur; u8 pad4[0x5C]; Buf buf[2]; s8 dx, dy; } Gfx;
extern s32 D_800499F0;
extern s32 D_800499F4;
extern s32 D_800499F8;
extern Gfx *D_80049A00;
extern u8 D_80049A5D;
extern u8 D_80049ED4;
extern s16 D_80050820;
extern s32 D_80050824;

void gfx_redisplay_last_frame(void) {
    s32 i;

    i = D_80049A00->cur ^ 1;
    DrawSync_v2(0);
    D_800499F4 = VSync_v3(-1) - D_800499F0;
    D_800499F4 = D_800499F4 < 0 ? 0 : D_800499F4;
    while (1) {
        if (D_800499F0 - VSync_v3(-1) <= 0) {
            break;
        }
        VSync_v3(0);
    }
    D_800499F0 = VSync_v3(-1) + D_800499F8;
    D_80050824 = gfx_measure_frame_time();
    D_80050820 = GetRCnt(0xF2000001);
    PutDispEnv_v5(&D_80049A00->buf[i].disp);
    PutDrawEnv_v3(&D_80049A00->buf[i].draw);
    if (D_80049A5D == 0) {
        SetDispMask_v3(1);
    } else {
        D_80049A5D = 0;
    }
    DrawOTag_v2(&D_80049A00->buf[i].ot[0x7FF]);
    D_80049A00->buf[i].disp.screen.x = D_80049A00->dx;
    D_80049A00->buf[i].disp.screen.y = D_80049A00->dy;
    D_80049ED4 = 1;
}
