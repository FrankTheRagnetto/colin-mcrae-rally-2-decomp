/* trk_is_point_in_triangle - Tells whether a point, seen from above, lies inside a given ground triangle. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { s32 x, y; } V2;
extern u16 D_800D7048;
extern V D_800DE3AC[3];
extern V2 D_800DE3D4;
extern V2 D_800DE3DC;
extern s32 D_800DE3E4;
u8 trk_get_ground_triangle(V *, s16);
s32 math_mul_fixed(s32, s32);

#define SIDE(a, b) \
    D_800DE3D4.x = t[b].x - t[a].x; \
    D_800DE3D4.y = t[b].z - t[a].z; \
    D_800DE3DC.y = -D_800DE3D4.x; \
    D_800DE3DC.x = D_800DE3D4.y; \
    D_800DE3D4.x = p->x - t[a].x; \
    D_800DE3D4.y = p->z - t[a].z; \
    D_800DE3E4 = math_mul_fixed(D_800DE3D4.x, D_800DE3DC.x) + math_mul_fixed(D_800DE3D4.y, D_800DE3DC.y);

s32 trk_is_point_in_triangle(V *p, s16 arg1, V *t) {
    if (t == NULL) {
        if (arg1 < 0 || arg1 >= D_800D7048) {
            return 0;
        }
        t = D_800DE3AC;
        if (!trk_get_ground_triangle(t, arg1)) {
            return 0;
        }
    }
    if (p->x < t[0].x && p->x < t[1].x && p->x < t[2].x) {
        return 0;
    }
    if (p->x > t[0].x && p->x > t[1].x && p->x > t[2].x) {
        return 0;
    }
    if (p->z < t[0].z && p->z < t[1].z && p->z < t[2].z) {
        return 0;
    }
    if (p->z > t[0].z && p->z > t[1].z && p->z > t[2].z) {
        return 0;
    }
    SIDE(0, 1)
    if (D_800DE3E4 >= 0) {
        SIDE(1, 2)
        if (D_800DE3E4 >= 0) {
            SIDE(2, 0)
            if (D_800DE3E4 >= 0) {
                return 1;
            }
        }
    }
    return 0;
}
