/* gfx_draw_stretched_picture - Draws a picture, or a part of it, stretched to fill any rectangle, optionally mirrored left-right or top-bottom, tinted and see-through if asked. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, abr; } Col;
typedef struct { u8 pad0[0xC]; s16 x, y; u8 pad10[4]; u16 cx, cy; u8 pad18[4]; Rect all; u16 mode; } Tex;
typedef struct {
    u8 tag[3]; u8 len;
    u8 r0, g0, b0, code;
    s16 x0, y0; u8 u0, v0; u16 clut;
    s16 x1, y1; u8 u1, v1; u16 tpage;
    s16 x2, y2; u8 u2, v2; u16 pad1;
    s16 x3, y3; u8 u3, v3; u16 pad2;
} Ft4;
void *gfx_alloc_packet(s32);
void sys_fill_memory(void *, s32, s32);
void gfx_queue_in_layer(u32, void *);
#define setPolyFT4(p) (p)->len = 9, (p)->code = 0x2C
#define setRGB0(p, r, g, b) (p)->r0 = r, (p)->g0 = g, (p)->b0 = b
#define setSemi(p, on) ((on) ? ((p)->code |= 2) : ((p)->code &= ~2))
#define setXY4(p, a, b, c, d, e, f, g, h) (p)->x0 = a, (p)->y0 = b, (p)->x1 = c, (p)->y1 = d, (p)->x2 = e, (p)->y2 = f, (p)->x3 = g, (p)->y3 = h
#define setUV4(p, a, b, c, d, e, f, g, h) (p)->u0 = a, (p)->v0 = b, (p)->u1 = c, (p)->v1 = d, (p)->u2 = e, (p)->v2 = f, (p)->u3 = g, (p)->v3 = h
static __inline__ s32 AND(s32 v, s32 m) { return v & m; }
#define getTPage(tp, abr, x, y) ((AND(tp, 3) << 7) | (AND(abr, 3) << 5) | (AND(y, 0x100) >> 4) | (((x) & 0x3C0) >> 6) | (((y) & 0x200) << 2))
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3F))

static inline s16 CLP(s16 u, s32 sw, s32 dw) { s32 r; s32 e; if (sw < dw) e = u - 1; else e = u; r = e + sw; if (r > 255) r = 255; return r; }
static inline u16 GP(s32 m, s32 abr, s32 x, s32 y) { return ((m & 3) << 7) | ((abr & 3) << 5) | ((y & 0x100) >> 4) | ((x & 0x3C0) >> 6) | ((y & 0x200) << 2); }
#define G2(tp, abr, x, y) ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3C0) >> 6) | (((y) & 0x200) << 2))
#define G3(tp, abr, x, y) ((((tp) & 3) << 7) | (((abr) & 3) << 5) | (AND(y, 0x100) >> 4) | (((x) & 0x3C0) >> 6) | (((y) & 0x200) << 2))
#define G4(tp, abr, x, y) ((((tp) & 3) << 7) | ((((abr) & 3) << 5) | (AND(y, 0x100) >> 4)) | (((x) & 0x3C0) >> 6) | (((y) & 0x200) << 2))
static inline s32 CLR(s16 u, s32 sw, s32 dw) { s32 e; if (sw < dw) e = u - 1; else e = u; return e + sw; }
static inline void Flip(Ft4 *p, s32 flip) {
    s32 a;
    s32 b;

    if (flip & 1) {
        b = p->u0 - 1;
        a = p->u1 - 1;
        if (p->u0 == 0) {
            b = 0;
            p->x0++;
            p->x2++;
        }
        p->u0 = p->u2 = a;
        p->u1 = p->u3 = b;
    }
    if (flip & 2) {
        b = p->v0 - 1;
        a = p->v2 - 1;
        if (p->v0 == 0) {
            b = 0;
            p->y0++;
            p->y1++;
        }
        p->v0 = p->v1 = a;
        p->v2 = p->v3 = b;
    }
}

s32 gfx_draw_stretched_picture(Tex *tex, Rect *src, Rect *dst, Col *col, s32 flip, u32 ot) {
    Ft4 *p[2];
    void *q[2];
    u8 two = 0;
    u8 k = 0;
    u8 abr = col->abr;
    u8 r = col->r >> 1;
    u8 g = col->g >> 1;
    u8 b = col->b >> 1;
    s16 u0, v0;
    s16 x0, y0, x1, y1;
    s32 t;
    u16 u1, v1;
    s32 tx;
    s32 t2; Ft4 **pp;
    s32 e;
    s32 mode;

    sys_fill_memory(p, 0, 8);
    sys_fill_memory(q, 0, 8);
    if (tex != 0) {
        if (src == 0) {
            src = &tex->all;
        }
        p[0] = gfx_alloc_packet(0x28);
        if (p[0] == 0) {
            return 0;
        }
        setPolyFT4(p[0]);
        setRGB0(p[0], r, g, b); if (abr) y1 = 0;
        if (abr == 0xFF) {
            abr = 0;
            setSemi(p[0], 0);
        } else {
            setSemi(p[0], 1);
            if (abr == 4) {
                abr = 1;
                two = 1;
                k = (r * r) >> 8;
            }
        }
        y0 = dst->y;
        x0 = dst->x;
        x1 = x0 + dst->w;
        y1 = y0 + dst->h;
        mode = tex->mode;
        tx = tex->x + (src->x >> (2 - mode));
        u0 = (src->x + ((tex->x & 0x3F) << (2 - mode))) & (0xFF >> mode);
        v0 = src->y + (u8)tex->y;
u1 = CLP(u0, src->w, dst->w);t2 = CLP(v0, src->h, dst->h); v1 = t2; if (v1) t2 = 0; if (u1) t2 = 0;
{ s32 m7 = (mode & 3) << 7; s32 ab; if (m7) t = 0; ab = m7 | ((abr & 3) << 5); p[0]->tpage = ab | (AND(tex->y, 0x100) >> 4) | ((tx & 0x3C0) >> 6) | ((tex->y & 0x200) << 2); }
        setXY4(p[0], x0, y0, x1, y0, x0, y1, x1, y1);
        setUV4(p[0], u0, v0, u1, v0, u0, v1, u1, v1);
        p[0]->clut = getClut(tex->cx, tex->cy);
        if (two) {
            p[1] = gfx_alloc_packet(0x28);
            setPolyFT4(p[1]);
            setSemi(p[1], 1);
            setRGB0(p[1], k, k, k);
            setXY4(p[1], x0, y0, x1, y0, x0, y1, x1, y1);
            setUV4(p[1], u0, v0, u1, v0, u0, v1, u1, v1);
p[1]->tpage = G4(mode, 2, tx, tex->y);
            p[1]->clut = getClut(tex->cx, tex->cy + 1);
            Flip(p[1], flip);
        }
        Flip(p[0], flip);
        pp = p;
        if (ot == 2) {
            gfx_queue_in_layer(2, p[0]);
            gfx_queue_in_layer(2, q[0]);
            gfx_queue_in_layer(2, pp[1]);
            gfx_queue_in_layer(2, q[1]);
        } else if (ot >= 4) {
            gfx_queue_in_layer(ot, p[0]);
            gfx_queue_in_layer(ot, q[0]);
            gfx_queue_in_layer(ot, pp[1]);
            gfx_queue_in_layer(ot, q[1]);
        } else {
            gfx_queue_in_layer(ot, q[1]);
            gfx_queue_in_layer(ot, pp[1]);
            gfx_queue_in_layer(ot, q[0]);
            gfx_queue_in_layer(ot, p[0]);
        }
        return 1;
    }
}
