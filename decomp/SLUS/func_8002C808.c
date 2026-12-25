/* gfx_count_model_points - Counts the corner points of a 3D model by finding the highest point number its faces use. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:10; u32 b:10; u32 c:10; u32 d:2; } Idx;
typedef struct { s32 pad[3]; Idx v; } Quad;
typedef struct { s32 pad[2]; Idx v; } Tri;
typedef struct { u16 nq; u16 nt; Quad *q; } Mesh;

s32 gfx_count_model_points(Mesh *arg0) {
    s32 max = 0;
    s32 i;
    Quad *q = arg0->q;
    Tri *t;

    for (i = 0; i < arg0->nq; i++, q++) {
        u32 w = *(u32 *)&q->v; s32 a = w & 0x3FF, b = (w >> 10) & 0x3FF, c = (w >> 20) & 0x3FF;
        if (max < a) max = a;
        if (max < b) max = b;
        if (max < c) max = c;
    }
    t = (Tri *)q;
    for (i = 0; i < arg0->nt; i++, t++) {
        u32 w = *(u32 *)&t->v; s32 a = w & 0x3FF, b = (w >> 10) & 0x3FF, c = (w >> 20) & 0x3FF;
        if (max < a) max = a;
        if (max < b) max = b;
        if (max < c) max = c;
    }

    return max / 3 + 1;
}
