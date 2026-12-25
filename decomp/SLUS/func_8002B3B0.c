/* gfx_set_up_lens - Sets the game's lens: how wide the view is, how near things are cut off, where the fog lies, and whether the picture is mirrored, as with the mirror cheat. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 SquareRoot12_v3(s32);                           /* extern */
extern s32 D_80010194;
typedef struct { u8 b[4]; } B4;
extern B4 D_80048850;
extern void *D_80049A00;
extern s32 D_80049C88;
extern s8 D_80049C8D;
extern s8 D_80049C8E;
extern s32 D_80049D28;
extern s32 D_80049D2C;
extern s32 D_80049D30;
extern s32 D_80049D40;
extern s32 D_80049D48;
extern s32 D_80049D50;
extern s32 D_80049D54;
extern s32 D_80056774;
extern s32 D_80056778;

void gfx_set_up_lens(s32 arg0, s32 arg1, s32 arg2, M2C_UNK arg3, s32 arg4, u8 arg5, u8 arg6) {
    B4 sp10;
    M2C_UNK var_a0;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v0;
    s32 var_a1;

    sp10 = D_80048850;
    D_80049C8D = arg5;
    D_80049C8E = arg6;
    if ((arg5 || arg6) && arg5 != arg6) {
        gfx_set_mirrored_view(0);
    } else {
        gfx_set_mirrored_view(1);
    }
    gfx_set_view_scale();
    temp_s0 = math_mul_fixed(0x8000, 0x8000);
    temp_s0_2 = SquareRoot12_v3(temp_s0 + math_mul_fixed(arg0, arg0)) * 4;
    D_80049D28 = math_div_fixed(0x8000, arg0);
    D_80049D2C = math_div_fixed(arg0, temp_s0_2);
    D_80049D30 = math_div_fixed(0x8000, temp_s0_2);
    arg1 = math_mul_fixed(arg1, 0x1C000);
    arg2 = math_mul_fixed(arg2, 0x1C000);
    D_80056778 = D_80056774 = 0x7FFFFFFF;
    D_80049D54 = arg0;
    temp_v0 = math_mul_fixed(arg0, ((s16 *)D_80049A00)[2]);
    var_a1 = arg1;
    D_80049D50 = temp_v0;
    if (var_a1 < 0) {
        var_a1 += 0x7FF;
    }
    temp_s1 = var_a1 >> 0xB;
    D_80049D40 = temp_s1;
    D_80049C88 = arg2;
    SetGeomScreen(temp_v0, var_a1);
    gfx_set_fog(arg3, arg4, &sp10);
    D_80010194 = D_80049D48;
}
