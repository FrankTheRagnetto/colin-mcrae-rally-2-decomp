/* gfx_set_background_color - Turns the automatic background fill on or off and sets its colour, with each part rounded to steps of 8. */
typedef signed char s8;
typedef unsigned char u8; typedef int s32;
typedef struct { u8 on, r, g, b; } RGB;
typedef struct { u8 p0[0x78]; RGB a; u8 p1[0x2078]; RGB b; } G;
extern G *D_80049A00;

void gfx_set_background_color(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    u8 r, g, b;
    u8 t0, t1, t2;

    t0 = arg1 & 0xF8; if ((arg1 & 7) >= 4) t0 += 8; arg1 = t0; r = arg1;
    t1 = arg2 & 0xF8; if ((arg2 & 7) >= 4) t1 += 8; arg2 = t1; g = arg2;
    t2 = arg3 & 0xF8; if ((arg3 & 7) >= 4) t2 += 8; arg3 = t2; b = arg3;
    D_80049A00->a.on = D_80049A00->b.on = arg0 == 1;
    D_80049A00->a.r = r;
    D_80049A00->a.g = g;
    D_80049A00->a.b = b;
    D_80049A00->b.r = r;
    D_80049A00->b.g = g;
    D_80049A00->b.b = b;
}
