/* gfx_draw_loading_wipe - Closes the screen to black a little at each step, from the top and the bottom towards the middle, while the next part of the game loads. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } R;
typedef struct { s16 ox, oy; u8 p[0x207C - 4]; } P;
typedef struct { u16 a; u16 cur; s16 w, h; u8 p[0x60 - 8]; P d[2]; } Env;
extern u8 D_80049101;
extern s32 D_80049104;
extern Env *D_80049A00;
void VSync_v3(s32);
void ClearImage2_v3(R *, s32, s32, s32);

void gfx_draw_loading_wipe(void) {
    s32 n = 1;
s32 m;

    if (D_80049A00->h > 256) {
        n = 2;
    }
m = n * 2;    {
        R a = (R){ 0, D_80049A00->d[D_80049A00->cur].oy + D_80049104, 640, m };
        R b = (R){ 0, (s16)(D_80049A00->d[D_80049A00->cur].oy + D_80049A00->h - 1) - D_80049104, 640, m };

        VSync_v3(0);
        ClearImage2_v3(&a, 0, 0, 0);
        ClearImage2_v3(&b, 0, 0, 0);
    }
    D_80049104 += m;
    D_80049101++;
}
