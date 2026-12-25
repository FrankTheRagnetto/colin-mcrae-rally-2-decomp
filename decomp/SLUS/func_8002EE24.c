/* gfx_queue_vertex_triangle - Turns three corners, each with its own place, colour and picture position, into one loose triangle for the end-of-view list. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 u, v; } UV;
typedef struct { V p; Col c; s32 u, v; } Vtx;
typedef struct { u8 pad0[0x20]; s16 w, h; } Tex;
typedef struct { Tex *tex; Col c[3]; UV uv[3]; } Prim;
void gfx_queue_world_triangle(V *, V *, V *, Prim *);

void gfx_queue_vertex_triangle(s32 arg0, Vtx *arg1, Vtx *arg2, Vtx *arg3, Tex *arg4) {
    V a, b, c;
    Prim p;

    a = arg1->p;
    b = arg2->p;
    c = arg3->p;
    p.c[0].r = arg1->c.r;
    p.c[0].g = arg1->c.g;
    p.c[0].b = arg1->c.b;
    p.c[0].a = arg1->c.a;
    p.c[1].r = arg2->c.r;
    p.c[1].g = arg2->c.g;
    p.c[1].b = arg2->c.b;
    p.c[1].a = arg2->c.a;
    p.c[2].r = arg3->c.r;
    p.c[2].g = arg3->c.g;
    p.c[2].b = arg3->c.b;
    p.c[2].a = arg3->c.a;
    if (arg4 != 0) {
        p.tex = arg4;
        p.uv[0].u = (arg1->u * arg4->w) >> 16;
        p.uv[0].v = (arg1->v * arg4->h) >> 16;
        p.uv[1].u = (arg2->u * arg4->w) >> 16;
        p.uv[1].v = (arg2->v * arg4->h) >> 16;
        p.uv[2].u = (arg3->u * arg4->w) >> 16;
        p.uv[2].v = (arg3->v * arg4->h) >> 16;
    } else {
        p.tex = 0;
    }
    gfx_queue_world_triangle(&a, &b, &c, &p);
}
