/* gfx_draw_three_colour_bar - Draws a horizontal bar that blends smoothly through three colours, built from a row of small coloured blocks. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 pad0[0x38]; u8 x38[4]; } Scr;
extern Scr *D_80049A00;
extern Col D_8005B574;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void math_scale_vector(V *, V *, s32);
void gfx_draw_color_box(u8 *, Rect *, Col *, s32);

#define CLAMP(dst, src) \
    t = (src) >> 16; \
    if (t > 255) { \
        t = 255; \
    } else if (t < 0) { \
        t = 0; \
    } \
    dst = t;

void gfx_draw_three_colour_bar(Rect *arg0, s32 arg1, u8 arg2, Col *arg3) {
    Rect r;
    V c0, c1, d0, v, c2, d1;
    Col col = D_8005B574;
    s32 i, half, t;

    r = *arg0;
    c0.x = arg3[0].r << 16;
    c0.y = arg3[0].g << 16;
    c0.z = arg3[0].b << 16;
    c1.x = arg3[1].r << 16;
    c1.y = arg3[1].g << 16;
    c1.z = arg3[1].b << 16;
    c2.x = arg3[2].r << 16;
    c2.y = arg3[2].g << 16;
    c2.z = arg3[2].b << 16;
    d0.x = c1.x - c0.x;
    d0.y = c1.y - c0.y;
    d0.z = c1.z - c0.z;
    d1.x = c2.x - c1.x;
    d1.y = c2.y - c1.y;
    d1.z = c2.z - c1.z;
    half = arg2 >> 1;
    for (i = 0; i < arg2; i++) {
        r.w = math_mul_fixed((i + 1) << 16, math_div_fixed(arg0->w << 16, arg2 << 16)) >> 16;
        r.w += arg0->x;
        r.w -= r.x;
        if (i <= half) {
            math_scale_vector(&v, &d0, math_div_fixed(i << 16, half << 16));
            v.x += c0.x;
            v.y += c0.y;
            v.z += c0.z;
        } else {
            math_scale_vector(&v, &d1, math_div_fixed((i - half) << 16, half << 16));
            v.x += c1.x;
            v.y += c1.y;
            v.z += c1.z;
        }
        CLAMP(col.r, v.x);
        CLAMP(col.g, v.y);
        CLAMP(col.b, v.z);
        gfx_draw_color_box(D_80049A00->x38, &r, &col, 1);
        r.x += r.w;
    }
}
