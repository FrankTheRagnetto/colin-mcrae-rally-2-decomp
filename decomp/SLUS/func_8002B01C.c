/* gfx_set_fog - Sets the fog: the distance where it begins, the distance where it is full, its colour and strength, and prepares the 256 shades in between. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 a, r, g, b; } Fog;
extern u8 D_800101A5;
extern s16 D_80013140[];
extern s32 D_80049D44;
extern s32 D_80049D48;
extern s32 D_80049D58;
extern s32 D_80056774;
extern s32 D_80056778;
extern Fog D_8005677C[];
void gfx_set_fog_depth_step(void);
s32 math_mul_fixed(s32, s32);

static inline s32 fade(s32 k, s32 v) { return -0x80 - ((k * (D_80013140[((u32)(v - 0x8000) >> 5) & 0xFFF] * 2 + 0x8000)) >> 16); }
static inline s32 wave(s32 v) { return D_80013140[((u32)(v - 0x8000) >> 5) & 0xFFF] * 2 + 0x8000; }
static inline s32 fade2(s32 k, s32 v) { return -0x80 - ((k * wave(v)) >> 16); }
static inline s32 fade3(s32 k, s32 i, s32 n) { s32 v; if (i < n) v = (i << 16) / n; else v = 0x10000; v = D_80013140[((u32)(v - 0x8000) >> 5) & 0xFFF] * 2 + 0x8000; return -0x80 - ((k * v) >> 16); }
void gfx_set_fog(s32 arg0, s32 arg1, u8 *arg2) {
    s32 k; u8 t;
    s32 i, n, v;
    s32 pad[2];

    t = arg2[3] >> 1; D_80049D58 = 0x80 - t; k = t;
    D_80049D44 = math_mul_fixed(arg0, 0x1C000) / 2048;
    if (D_80049D44 > D_80056774) D_80049D44 = D_80056774;
    D_80049D48 = math_mul_fixed(arg1, 0x1C000) / 2048;
    if (D_80049D48 > D_80056778) D_80049D48 = D_80056778;
    gfx_set_fog_depth_step();
    D_80056774 = D_80049D44;
    D_80056778 = D_80049D48;
    n = (D_80056778 - D_80056774) >> (D_800101A5 - 2);
    n -= n / 8;
    for (i = 0; i < 256; i++) {
        v = i < n ? (i << 16) / n : 0x10000;
        D_8005677C[i].a = fade3(k, i, n);
        D_8005677C[i].r = arg2[0] * (0x80 - D_8005677C[i].a) / 128;
        D_8005677C[i].g = arg2[1] * (0x80 - D_8005677C[i].a) / 128;
        D_8005677C[i].b = arg2[2] * (0x80 - D_8005677C[i].a) / 128;
    }
}
