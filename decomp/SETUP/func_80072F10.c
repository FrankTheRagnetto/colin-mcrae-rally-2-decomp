/* menu_fit_route_to_map - Finds the middle of a stage's road and the scale that makes it fit the map window, making it smaller and shifting it if it would run under the corner map. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct { s32 x, y, z; s32 p[4]; } Pt;
typedef struct { Pt *p; s32 n; s32 f8; s32 cx, cy, cz; s32 k; } Map;

void menu_fit_route_to_map(Map *o) {
    s32 maxx = 0x83000000;
    s32 maxz = 0x83000000;
    s32 minx = 0x7D000000;
    s32 minz = 0x7D000000;
    s32 i, dx, dz, x, y;
    Pt *p;
    u8 hit;

    for (i = 0; i < o->n; i++) {
        p = &o->p[i];
        if (p->x > maxx) {
            maxx = p->x;
        }
        if (p->x < minx) {
            minx = p->x;
        }
        if (p->z > maxz) {
            maxz = p->z;
        }
        if (p->z < minz) {
            minz = p->z;
        }
    }
    dx = maxx - minx;
    dz = maxz - minz;
    if (dx < dz) {
        o->k = math_div_fixed(0xCCCC, dz);
    } else {
        o->k = math_div_fixed(0xCCCC, dx);
    }
    hit = 0;
    o->cx = (maxx + minx) / 2;
    o->cy = 0;
    o->cz = (maxz + minz) / 2;
    for (i = 0; i < o->n; i++) {
        p = &o->p[i];
        x = math_mul_fixed(p->x - o->cx, o->k) + 0x8000;
        y = math_mul_fixed(-math_mul_fixed(p->z - o->cz, o->k) + 0x7180, 0x120B4);
        if (x > 0xB000 && y < 0x5000) {
            hit = 1;
        }
    }
    if (hit) {
        o->k = math_mul_fixed(o->k, 0xAA00);
        o->cx += math_div_fixed(0x1700, o->k);
        o->cz += math_div_fixed(0x19F0, o->k);
    }
}
