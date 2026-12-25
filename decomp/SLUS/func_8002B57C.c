/* gfx_set_view_window - Places one player's view on the screen: its rectangle and centre in each of the two picture buffers, cut so that it never leaves the buffer. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s16 x, y, w, h; } R;
typedef struct { s16 x, y; } P;
typedef struct { u8 p0[0x58]; s16 x, y; u8 p1[0x58]; s16 cx, cy; u8 p2[0x1FC4]; } B;
typedef struct { s32 f0; s16 w, h; B b[2]; } G;
typedef struct { u8 p[0x60]; R r[2]; P c[2]; u8 q[0xC]; R full; u8 s[8]; P half; } O;
extern G *D_80049A00;
void gfx_set_view_window(O *arg0, R *arg1) {
    s32 i;
    G *g;
    R *p;
    arg0->full.x = 0;
    arg0->full.y = 0;
    arg0->full.w = arg1->w;
    g = D_80049A00;
    arg0->full.h = arg1->h;
    for (i = 0; i < 2; i++) {
        arg0->half.x = arg1->w / 2;
        arg0->half.y = arg1->h / 2;
        arg0->c[i].x = arg0->half.x + (g->b[i].x + arg1->x);
        arg0->c[i].y = arg0->half.y + (g->b[i].y + arg1->y);
        p = ((O *)((R *)arg0 + i))->r;
        p->x = g->b[i].x + arg1->x;
        p->y = g->b[i].y + arg1->y;
        p->w = arg1->w;
        p->h = arg1->h;
        if (arg0->r[i].x < g->b[i ^ 1].cx) arg0->r[i].x = g->b[i ^ 1].cx;
        if (arg0->r[i].y < g->b[i ^ 1].cy) arg0->r[i].y = g->b[i ^ 1].cy;
        if (arg0->r[i].x + arg0->r[i].w > g->b[i ^ 1].cx + g->w) arg0->r[i].w -= (arg0->r[i].x + arg0->r[i].w) - (g->b[i ^ 1].cx + g->w);
        if (arg0->r[i].y + arg0->r[i].h > g->b[i ^ 1].cy + g->h) arg0->r[i].h -= (arg0->r[i].y + arg0->r[i].h) - (g->b[i ^ 1].cy + g->h);
    }
}
