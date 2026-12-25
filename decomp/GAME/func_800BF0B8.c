/* gfx_init_wheel_spray - Sets how hard the mud and water thrown by the wheels fly, from a wanted height and flight time, and clears the timers of every wheel. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_800E1BFC;
extern s32 D_800E1C00;
extern s32 D_800E1C04;
extern s32 D_800E1C08;
extern s32 D_800E1C0C;
extern u8 D_800E1C1C[6][4];
extern s8 D_800E1C34;
extern s16 D_800E1C36;
extern s16 D_800E1C38;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
s32 func_8003E284(s32);

s32 gfx_init_wheel_spray(s32 arg0, s32 arg1) {
    s32 ret;
    s32 i, j;

    D_800E1BFC = arg1;
    D_800E1C00 = math_div_fixed(math_mul_fixed(0x40000, arg0), D_800E1BFC);
    D_800E1C04 = math_mul_fixed(D_800E1C00, 0x8000);
    D_800E1C08 = math_mul_fixed(D_800E1C00, 0x5553);
    D_800E1C0C = math_reciprocal_fixed(func_8003E284(math_mul_fixed(D_800E1C00, D_800E1C00) + (math_mul_fixed(D_800E1C00, D_800E1C00) + math_mul_fixed(D_800E1C08, D_800E1C08))) * 4);
    ret = math_div_fixed(math_mul_fixed(0x80000, arg0), math_mul_fixed(D_800E1BFC, D_800E1BFC));
    D_800E1C34 = math_div_fixed(arg1, 0xC0000) >> 16;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 4; j++) {
            D_800E1C1C[i][j] = 0;
        }
    }
    D_800E1C36 = D_800E1C38 = -1;
    return ret;
}

