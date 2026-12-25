/* race_set_stage_temperatures - Works out the temperature of each of the four stages of a rally day from the country, the weather and the time of day: hottest from noon to four, coldest at night, cooler in bad weather. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u32 a, b; } Res;
typedef struct { u8 p0[0x540]; Res r[28]; u8 p1[0x39]; u8 f659[32]; } Save;
extern Save D_8004FE54;
extern s32 D_80074D4C[];
extern s32 D_80074D70[];
extern s32 D_80074D94[];
extern s32 D_80074DB8[];
u16 trk_get_stage_hour(u8, s32, u8);
u8 track_get_rally(void);

void race_set_stage_temperatures(s32 arg0) {
    u32 t;
    s32 i, k, lo, hi;
    u32 n;
    s32 x;
    s32 idx = arg0 * 4;

    for (i = 0; i < 4; idx++, i++) {
        t = D_8004FE54.r[idx].a;
        if (t) lo = 0;
        n = t;
        if (n >= 6) {
            n -= 3;
        }
        if (D_8004FE54.r[idx].b >= 6) {
            n = n + (D_8004FE54.r[idx].b - 3);
        } else {
            n = n + D_8004FE54.r[idx].b;
        }
        k = math_div_fixed(n << 0x10, 0xA0000);
        if (k < 0) {
            k = 0;
        } else if (k > 0x10000) {
            k = 0x10000;
        }
        k = 0x10000 - k;
        hi = D_80074D4C[track_get_rally()] + math_mul_fixed(D_80074D70[track_get_rally()], k);
        lo = D_80074D94[track_get_rally()] + math_mul_fixed(D_80074DB8[track_get_rally()], k);
        x = trk_get_stage_hour(track_get_rally(), idx, 0);
        if (x <= 500 || x >= 2100) {
            D_8004FE54.f659[idx] = lo >> 0x10;
        } else if (x >= 1200 && x <= 1600) {
            D_8004FE54.f659[idx] = hi >> 0x10;
        } else if (x < 1200) {
            k = (x / 100) << 0x10;
            D_8004FE54.f659[idx] = (lo + math_mul_fixed(hi - lo, math_div_fixed(k - 0x50000, 0x70000))) >> 0x10;
        } else {
            k = (x / 100) << 0x10;
            D_8004FE54.f659[idx] = (hi + math_mul_fixed(lo - hi, math_div_fixed(k - 0x100000, 0x50000))) >> 0x10;
        }
    }
}
