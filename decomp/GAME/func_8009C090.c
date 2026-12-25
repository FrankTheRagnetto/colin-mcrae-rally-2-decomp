/* trk_build_object_collision_box - Builds the collision box of a box-shaped piece of scenery from the sizes stored with the stage. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 dx, dz, y0, y1, w, h; } Def;
typedef struct { s32 unk0; Def *def; } Holder;
typedef struct { s32 unk0; Holder *unk4; } Src;
typedef struct { s32 w; s32 h; s32 y0; s32 y1; V3 a; V3 b; u8 done; V3 c[4]; u8 pad5C[0x30]; s32 unk8C; V3 *pos; } Box;

void trk_build_object_collision_box(Box *arg0, Src *arg1, V3 *arg2) {
    V3 p;
    V3 q;
    s32 i;
    Def *d = arg1->unk4->def;

    if (arg0->done == 0) {
        arg0->w = d->w << 9;
        arg0->h = d->h << 9;
        arg0->a.x = d->dx << 9;
        arg0->a.y = 0;
        arg0->a.z = d->dz << 9;
        arg0->b.x = d->dz << 9;
        arg0->b.y = 0;
        arg0->b.z = -(d->dx << 9);
        arg0->y0 = (d->y0 << 9) + arg2->y;
        arg0->y1 = (d->y1 << 9) + arg2->y;
        arg0->pos = arg2;
        arg0->unk8C = 0;
        math_scale_vector(&p, &arg0->a, arg0->w);
        math_scale_vector(&q, &arg0->b, arg0->h);
        arg0->c[1].x = p.x + q.x;
        arg0->c[1].z = p.z + q.z;
        arg0->c[0].x = p.x - q.x;
        arg0->c[0].z = p.z - q.z;
        math_scale_vector(&p, &p, 0xFFFF0000);
        arg0->c[2].x = p.x - q.x;
        arg0->c[2].z = p.z - q.z;
        arg0->c[3].x = p.x + q.x;
        arg0->c[3].z = p.z + q.z;
        for (i = 0; i < 4; i++) {
            arg0->c[i].x += arg2->x;
            arg0->c[i].y = arg0->y1;
            arg0->c[i].z += arg2->z;
        }
        arg0->done = 1;
    }
}
