/* snd_read_volume_curve - Reads the loudness, in percent, for the current revs from an engine sound curve, blending between its two nearest points. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 n; s32 min; s32 max; s32 unkC; u8 *tab; } Curve;

s32 snd_read_volume_curve(s32 arg0, Curve *arg1) {
    s32 range = arg1->max - arg1->min;
    s32 step = range / arg1->n;
    s32 x = arg0 - arg1->min;
    s32 i = x * arg1->n / range;
    s32 f;

    if (step > 0) {
        f = x % step * 100 / step;
        return arg1->tab[i] * (100 - f) / 100 + arg1->tab[i + 1] * f / 100;
    }
    return arg1->tab[i];
}
