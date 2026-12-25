/* func_80043D1C -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK TestEvent(s32);                             /* extern */
extern s32 D_8005A97C;
extern s32 D_8005A980;
extern s32 D_8005A984;
extern s32 D_8005A988;
extern volatile s32 D_8005A9AC;
extern volatile s32 D_8005A9B0;
extern volatile s32 D_8005A9B4;
extern volatile s32 D_8005A9B8;

s32 func_80043D1C(void) {
    s32 temp_s0;

    do {
        temp_s0 = D_8005A9AC + (D_8005A9B0 * 2) + (D_8005A9B4 * 4) + (D_8005A9B8 * 8);
    } while (temp_s0 == 0);
    TestEvent(D_8005A97C);
    TestEvent(D_8005A980);
    TestEvent(D_8005A984);
    TestEvent(D_8005A988);
    D_8005A9B8 = 0;
    D_8005A9B4 = D_8005A9B8;
    D_8005A9B0 = D_8005A9B4;
    D_8005A9AC = D_8005A9B0;
    return temp_s0 >> 1;
}
