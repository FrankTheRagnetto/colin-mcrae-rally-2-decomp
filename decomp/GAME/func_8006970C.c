/* race_draw_demo_state - Draws the self-playing demo: the race without speed or timer, and one line of text at the top left. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 unk0; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern u8 D_800D6BB8[];

void race_draw_demo_state(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 & 0xFF;
    gfx_prepare_player_view(arg0, temp_s0, 0);
    text_draw_string(2, text_get_string(0x71), (s16) ((0x1E * D_80049A00->w) / 640), (s16) ((0x43 * D_80049A00->h) / 480), D_800D6BB8, 0x11);
    gfx_draw_player_view(arg0, temp_s0);
}
