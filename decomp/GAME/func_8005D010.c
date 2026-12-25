/* gfx_color_sky_dome - Paints the sky dome with a smooth blend from one colour at the bottom to another at the top, and mixes in a separate colour at the sun. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, code; } Rgb;
extern s32 D_800D6A6C, D_800D6A74;
extern Rgb D_800D6AB0, D_800D6AB4, D_800D6AB8;
extern s32 D_800D6ACC;
extern s32 D_800D8F10;
extern s32 *D_800D8F14;
extern Rgb ***D_800D8F18;
extern Rgb **D_800D8F1C;
extern u16 *D_800D8F24;
extern u16 D_800D8F28, D_800D8F2A;
extern s32 GetVideoMode_v2[];
s32 math_mul_fixed(s32, s32);

void gfx_color_sky_dome(Rgb *lo, Rgb *hi, Rgb *mix, s32 k) {
    Rgb c;
    s32 dr, dg, db;
    s32 i, j, f, n;
    Rgb **p;

    dr = hi->r - lo->r;
    dg = hi->g - lo->g;
    db = hi->b - lo->b;
    D_800D6AB0 = *hi;
    D_800D6AB4 = *mix;
    D_800D6AB8 = *lo;
    D_800D6ACC = k;
    if (GetVideoMode_v2[4] == 0) return;
    for (i = 0; i < D_800D8F2A; i++) {
        f = D_800D8F14[i];
        f = math_mul_fixed(f - D_800D6A6C, D_800D6A74);
        if (f < 0) f = 0;
        else if (f > 0x10000) f = 0x10000;
        c = **D_800D8F18[i];
        c.r = lo->r + (f * dr >> 16);
        c.g = lo->g + (f * dg >> 16);
        c.b = lo->b + (f * db >> 16);
        n = D_800D8F24[i];
        p = D_800D8F18[i];
        for (j = 0; j < n; j++) **p++ = c;
    }
    f = D_800D8F10;
    f = math_mul_fixed(f - D_800D6A6C, D_800D6A74);
    if (f < 0) f = 0;
    else if (f > 0x10000) f = 0x10000;
    c = **D_800D8F1C;
    c.r = lo->r + (f * dr >> 16);
    c.g = lo->g + (f * dg >> 16);
    c.b = lo->b + (f * db >> 16);
    c.r = (k * mix->r + (0x10000 - k) * c.r) >> 16;
    c.g = (k * mix->g + (0x10000 - k) * c.g) >> 16;
    c.b = (k * mix->b + (0x10000 - k) * c.b) >> 16;
    p = D_800D8F1C;
    for (j = 0; j < D_800D8F28; j++) **p++ = c;
}
