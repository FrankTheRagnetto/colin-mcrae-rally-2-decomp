/* gfx_find_skid_mark_centres - Finds the middle of the patch under each of the first car's four wheels, which is where the next piece of tyre mark is laid. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec a; s32 padC[3]; Vec b; s32 pad24[3]; } Seg;
extern Vec D_800E3A3C[][4];
Seg *gfx_get_car_shadow(s32);

void gfx_find_skid_mark_centres(s32 arg0) {
    s32 i;
    Seg *s;

    if (arg0 <= 0 && gfx_get_car_shadow(arg0) != 0) {
        for (i = 0; i < 4; i++) {
            s = &gfx_get_car_shadow(arg0)[i];
            D_800E3A3C[arg0][i].x = s->a.x + s->b.x;
            D_800E3A3C[arg0][i].y = s->a.y + s->b.y;
            D_800E3A3C[arg0][i].z = s->a.z + s->b.z;
            math_scale_vector(&D_800E3A3C[arg0][i], &D_800E3A3C[arg0][i], 0x8000);
        }
    }
}
