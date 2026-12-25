/* race_format_knockout_time - Writes the time of one driver in a knockout match as minutes, seconds and hundredths, optionally making the figures run up from zero to the final time. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u32 a : 5; u32 b : 5; u32 c : 22; u32 t0, t1; } Rec;
extern u8 D_80054B6C[];
extern u8 D_8005B96C[];
extern u8 D_8005B974[];
extern s8 D_800D7250;
extern u32 D_800D7254;
extern u32 D_800D7258;
s8 ai_get_computer_driver(u8);

u8 *race_format_knockout_time(Rec *r, s32 arg1, u8 arg2) {
    s32 t0 = r->t0;
    s32 t1 = r->t1;

    if (arg2) {
        if (r->t0 - 39 >= D_800D7254) {
            D_800D7254 += 39;
        } else {
            D_800D7254 = r->t0;
        }
        if (r->t1 - 39 >= D_800D7258) {
            D_800D7258 += 39;
        } else {
            D_800D7258 = r->t1;
        }
        t0 = D_800D7254;
        t1 = D_800D7258;
        if (t0 == r->t0 && t1 == r->t1) {
            D_800D7250 = 1;
        }
    }
    if (arg1 == 0) {
        if (r->a == 0x1F) {
            return D_8005B96C;
        }
        if (ai_get_computer_driver(r->a) != -1) {
            sprintf(D_80054B6C, D_8005B974, t0 / 6000, t0 % 6000 / 100, t0 % 100);
        } else {
            sprintf(D_80054B6C, D_8005B974, t0 / 6000, t0 % 6000 / 100, t0 % 100);
        }
    } else if (arg1 == 1) {
        if (r->b == 0x1F) {
            return D_8005B96C;
        }
        ai_get_computer_driver(r->b);
        sprintf(D_80054B6C, D_8005B974, t1 / 6000, t1 % 6000 / 100, t1 % 100);
    }
    return D_80054B6C;
}
