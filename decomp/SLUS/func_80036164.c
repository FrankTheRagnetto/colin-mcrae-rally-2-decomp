/* gfx_draw_picture_flipped - Draws a whole flat picture at a given place on the screen, mirrored if asked, and skips it when it would fall entirely off the screen. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad[0x1C]; Rect r; } Spr;
typedef struct { s32 p0; s16 w, h; } Scr;
extern Scr *D_80049A00;
void gfx_draw_plain_picture(Spr *, Rect *, Rect *, u8 *, s32);
void gfx_draw_stretched_picture(Spr *, Rect *, Rect *, u8 *, s32, s32);
static inline s32 same(Rect *a, Rect *b) { return a->w == b->w && a->h == b->h; }

void gfx_draw_picture_flipped(Spr *spr, s16 x, s16 y, u8 *col, s32 rot, s32 z) {
    Rect src, dst, r[2];
    Rect *s = &src; Rect *t; Rect *p;
    s32 n;

    dst = spr->r;
    src = dst;
    dst.x = x;
    dst.y = y;
    if (x <= D_80049A00->w && y <= D_80049A00->h && x + dst.w >= 0 && y + dst.h >= 0) {
    t = s; p = r;
    if (!(t->w == dst.w && t->h == dst.h && !(src.x & 1) && col[3] != 4 && rot == 0)) {
        gfx_draw_stretched_picture(spr, t, &dst, col, rot, z);
    } else {
    r[0] = src;
    r[1] = dst;
    n = r[0].w;
    do {
        if (n < 0x80) {
            r[1].w = n;
            r[0].w = n;
            gfx_draw_plain_picture(spr, &r[0], &r[1], col, z);
        } else {
            p[1].w = 0x80;
            p[0].w = 0x80;
            gfx_draw_plain_picture(spr, &r[0], &r[1], col, z);
            r[1].x += 0x80;
            r[0].x += 0x80;
        }
        n -= 0x80;
    } while (n > 0);
    }
    }
}
