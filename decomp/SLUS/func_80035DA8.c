/* gfx_draw_filled_box - Draws a rectangle filled with one colour, solid or see-through, in the chosen layer of the picture. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s16 x, y, w, h; } R;
typedef struct { u8 r, g, b, cd; } C;
typedef struct { u8 t0, t1, t2, len; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } PF4;
void SetDrawMode_v4(void *, s32, s32, s32, R *);
void sys_fill_memory(void *, s32, s32);
void *gfx_alloc_packet(s32);
void gfx_queue_in_layer(u32, void *);
#define BOX(p, q) \
    (p)->x0 = (q)->x; (p)->y0 = (q)->y; \
    (p)->x1 = (q)->x + (q)->w; (p)->y1 = (q)->y; \
    (p)->x2 = (q)->x; (p)->y2 = (q)->y + (q)->h; \
    (p)->x3 = (q)->x + (q)->w; (p)->y3 = (q)->y + (q)->h;
s32 gfx_draw_filled_box(s32 arg0, R *arg1, C *arg2, u32 arg3) {
    PF4 *f[2];
    void *m[2];
    PF4 **p;
    u8 r = arg2->r;
    u8 g = arg2->g;
    u8 b = arg2->b;
    u8 two;
    u8 grey;
    sys_fill_memory(f, 0, 8);
    sys_fill_memory(m, 0, 8);
    f[0] = gfx_alloc_packet(0x18);
    f[0]->len = 5;
    f[0]->code = 0x28;
    f[0]->r0 = r;
    f[0]->g0 = g;
    f[0]->b0 = b;
    BOX(f[0], arg1)
    two = 0;
    grey = 0;
    if (arg2->cd == 0xFF) {
        f[0]->code &= ~2;
    } else {
        f[0]->code |= 2;
        m[0] = gfx_alloc_packet(0xC);
        if (arg2->cd != 4) {
            SetDrawMode_v4(m[0], 0, 1, (arg2->cd & 3) << 5, NULL);
        } else {
            SetDrawMode_v4(m[0], 0, 1, 0x20, NULL);
            two = 1;
            grey = (u32)(r * r) >> 8;
        }
    }
    if (two) {
        f[1] = gfx_alloc_packet(0x18);
        m[1] = gfx_alloc_packet(0xC);
        f[1]->len = 5;
        f[1]->code = 0x28;
        f[1]->code |= 2;
        f[1]->r0 = grey;
        f[1]->g0 = grey;
        f[1]->b0 = grey;
        BOX(f[1], arg1)
        SetDrawMode_v4(m[1], 0, 1, 0x40, NULL);
    }
    p = f;
    if (arg3 == 2) {
        gfx_queue_in_layer(2, f[0]);
        gfx_queue_in_layer(2, m[0]);
        gfx_queue_in_layer(2, p[1]);
        gfx_queue_in_layer(2, m[1]);
    } else if (arg3 >= 4) {
        gfx_queue_in_layer(arg3, f[0]);
        gfx_queue_in_layer(arg3, m[0]);
        gfx_queue_in_layer(arg3, p[1]);
        gfx_queue_in_layer(arg3, m[1]);
    } else {
        gfx_queue_in_layer(arg3, m[1]);
        gfx_queue_in_layer(arg3, p[1]);
        gfx_queue_in_layer(arg3, m[0]);
        gfx_queue_in_layer(arg3, f[0]);
    }
    return 1;
}
