/* gfx_draw_plain_picture - Draws a picture, or a part of it, on screen at its natural size, tinted and see-through if asked; one special look draws it twice, once brightening and once darkening. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 p0[3]; u8 len; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 w, h; } Sprt;
typedef struct { u32 tag; u32 code[2]; } DrMode;
typedef struct { u8 p0[0xC]; s16 x, y; u8 p10[4]; u16 cx, cy; u8 p18[4]; Rect rect; u16 mode; } Tex;
typedef struct { u8 r, g, b, cd; } Col;
void *gfx_alloc_packet(s32);
void sys_fill_memory(void *, s32, s32);
void gfx_queue_in_layer(u32, void *);
void SetDrawMode_v4(DrMode *, s32, s32, s32, s32);
#define getTPage(tp, abr, x, y) ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3C0) >> 6) | (((y) & 0x200) << 2))
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3F))
#define setSprt(p) (p)->len = 4, (p)->code = 0x64
#define setSemiTrans(p, abe) ((abe) ? ((p)->code |= 2) : ((p)->code &= ~2))
#define setRGB0(p, r, g, b) (p)->r0 = r, (p)->g0 = g, (p)->b0 = b

#define TP(tp, abr, tx, y) ((tp) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) | (tx) | (((y) & 0x200) << 2))

s32 gfx_draw_plain_picture(Tex *arg0, Rect *arg1, Rect *arg2, Col *arg3, u32 arg4) {
    Sprt *sp[2];
    DrMode *dm[2];
    u8 two;
    s32 abr;
    u32 sq;
    u16 u, v; u16 x, y; s32 r, g, b; u8 r2; s32 ty2, tp0; s32 m; s32 px; u16 w; u16 tt; Sprt **pp;
    s32 tpage, tp, tx, ty;

    abr = arg3->cd;
    sys_fill_memory(sp, 0, 8);
    sys_fill_memory(dm, 0, 8);
    sq = 0;
    two = 0;
    if (arg0 != NULL) {
        if (arg1 == NULL) {
            arg1 = &arg0->rect;
        }
        b = arg3->b >> 1; g = arg3->g >> 1; r = arg3->r >> 1; r2 = r;
        sp[0] = gfx_alloc_packet(0x14);
        dm[0] = gfx_alloc_packet(0xC);
        if (sp[0] == NULL || dm[0] == NULL) {
            return 0;
        }
        setSprt(sp[0]);
        setRGB0(sp[0], r, g, b);
        if (abr == 0xFF) {
            abr = 0;
            setSemiTrans(sp[0], 0);
        } else {
            setSemiTrans(sp[0], 1);
            if (abr == 4) {
                abr = 1;
                two = 1;
                sq = (u32)(r2 * r2) >> 8;
            }
        }
m = arg0->mode; px = arg0->x + (arg1->x >> (2 - m));u = (arg1->x + ((arg0->x & 0x3F) << (2 - m))) & (0xFF >> m);v = arg1->y + (arg0->y & 0xFF);tpage = getTPage(m, abr, px, (ty = arg0->y));
        x = arg2->x;
        y = arg2->y;
        if (abr != 0xFF) {
            SetDrawMode_v4(dm[0], 0, 1, tpage, 0);
        }
        sp[0]->x0 = x;
        sp[0]->y0 = y;
        sp[0]->u0 = u;
        sp[0]->v0 = v;
        sp[0]->w = arg1->w;
        sp[0]->h = arg1->h;
        sp[0]->clut = getClut(arg0->cx, arg0->cy);
        if (two) {
            sp[1] = gfx_alloc_packet(0x14);
            dm[1] = gfx_alloc_packet(0xC);
            setSprt(sp[1]);
            setSemiTrans(sp[1], 1);
            setRGB0(sp[1], sq, sq, sq);
            sp[1]->x0 = x;
            sp[1]->y0 = y;
            sp[1]->u0 = u;
            sp[1]->v0 = v;
            sp[1]->w = arg1->w;
            sp[1]->h = arg1->h;
            sp[1]->clut = getClut(arg0->cx, arg0->cy);
            ty2 = arg0->y; tpage = getTPage(m, 2, px, ty2); SetDrawMode_v4(dm[1], 0, 1, tpage, 0);
        }
        if (abr != 0xFF) {
            pp = sp;
            if (arg4 == 2) {
                gfx_queue_in_layer(arg4, sp[0]);
                gfx_queue_in_layer(arg4, dm[0]);
                gfx_queue_in_layer(arg4, pp[1]);
                gfx_queue_in_layer(arg4, dm[1]);
            } else if (arg4 >= 4) {
                gfx_queue_in_layer(arg4, sp[0]);
                gfx_queue_in_layer(arg4, dm[0]);
                gfx_queue_in_layer(arg4, pp[1]);
                gfx_queue_in_layer(arg4, dm[1]);
            } else {
                gfx_queue_in_layer(arg4, dm[1]);
                gfx_queue_in_layer(arg4, pp[1]);
                gfx_queue_in_layer(arg4, dm[0]);
                gfx_queue_in_layer(arg4, sp[0]);
            }
        } else {
            gfx_queue_in_layer(arg4, sp[0]);
        }
        return 1;
    }
}
