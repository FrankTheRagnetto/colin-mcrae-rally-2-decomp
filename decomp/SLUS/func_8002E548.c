/* gfx_queue_world_triangle_packed - Adds one loose triangle, such as a piece of skid mark or a raindrop, to the list drawn at the end of the view; the corners arrive already in short form. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s32 x, y; } P2;
typedef struct { u16 unk0, clut; u16 unk4, tpage; u16 unk8, unkA; u16 x; u8 y, unkF; u8 a[0x14]; u16 mode; } Tex;
typedef struct { Tex *tex; u8 r, g, b, a; u8 p[8]; u8 u0, v0, u1, v1, u2, v2; } Src;
typedef struct { u16 bl : 8; u16 semi : 1; u16 pri : 7; } Attr;
typedef struct {
    P2 a, b, c;
    u8 r, g;
    Attr s;
    u8 u0, v0; u16 clut;
    u8 u1, v1; u16 tpage;
    u8 u2, v2; u8 textured; u8 layer;
} Tri;
extern s16 D_80049D70;
extern s16 D_80049D72;
extern u8 D_80049D74;
extern Tri D_80056ED8[];

void gfx_queue_world_triangle_packed(P2 *arg0, P2 *arg1, P2 *arg2, Src *arg3) {
    Tri *t;
    Tex *x;
    s32 u, v, m, mode, on, h;

    if (D_80049D70 < 100) {
        t = &D_80056ED8[D_80049D70];
        t->a.x = arg0->x;
        t->a.y = arg0->y;
        t->b.x = arg1->x;
        t->b.y = arg1->y;
        t->c.x = arg2->x;
        t->c.y = arg2->y;
        t->r = arg3->r;
        t->g = arg3->g;
        t->s.bl = arg3->b;
        ((Attr *)&t->s)->semi = arg3->a != 0xFF;
        x = arg3->tex;
        if (x) {
mode = x->mode;on = 2 - mode;t->clut = x->clut;t->tpage = x->tpage;u = (x->x & 0x3F) << on;v = x->y;t->u0 = (arg3->u0 + u) & (0xFF >> mode); t->u1 = (arg3->u1 + u) & (0xFF >> mode); t->u2 = (arg3->u2 + u) & (0xFF >> mode);t->v0 = arg3->v0 + v; t->v1 = arg3->v1 + v; t->v2 = arg3->v2 + v;            t->textured = 1;
        } else {
            t->textured = 0;
        }
        ((Attr *)&t->s)->pri = D_80049D74;
        t->layer = D_80049D72;
        D_80049D70++;
    }
}
