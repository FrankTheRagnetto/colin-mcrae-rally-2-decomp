/* trk_get_square_at_point - Tells which square of the stage's map a point stands on, or that it is outside the map. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, z; } Org;
extern Org D_800583C0;
extern s32 D_800584D4;
extern s32 D_800584D8;
extern s32 D_800584DC;

static inline void cell(V3 *p, s32 *c) {
    c[0] = (p->x - (D_800583C0.x - D_800584D8)) / 64 >> 16;
    c[1] = (D_800583C0.z + D_800584D8 - p->z) / 64 >> 16;
}

s16 trk_get_square_at_point(V3 *arg0) {
    s32 c[2];

    cell(arg0, c);
    if (c[0] >= 0 && c[0] < D_800584DC && c[1] >= 0 && c[1] < D_800584D4) {
        return c[0] + c[1] * D_800584DC;
    }
    return -1;
}
