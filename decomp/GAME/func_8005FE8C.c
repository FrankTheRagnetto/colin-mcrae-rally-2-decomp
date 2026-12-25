/* car_set_mud_limits - Works out how fast each area of the car's paintwork gets muddy and how much mud it can hold, in proportion to its size. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 u0; s16 w, h; s32 p[2]; u16 a, b; s16 c, d; u8 e; u8 q[3]; } E;
extern s32 D_800D6B2C;
extern E D_800D8FB8[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);

void car_set_mud_limits(void) {
    s32 i, r, n;
    s32 max = 0;

    for (i = 0; i < D_800D6B2C; i++) {
        n = D_800D8FB8[i].w * D_800D8FB8[i].h;
        if (max < n) {
            max = n;
        }
    }
    for (i = 0; i < D_800D6B2C; i++) {
        n = D_800D8FB8[i].w * D_800D8FB8[i].h;
        r = math_div_fixed(n << 16, max << 16);
        D_800D8FB8[i].a = math_mul_fixed(r, 0x100);
        D_800D8FB8[i].b = math_mul_fixed(r, 0x7D0);
        D_800D8FB8[i].e = 0;
        D_800D8FB8[i].c = 0;
        D_800D8FB8[i].d = 0;
    }
    for (i = 2; i < D_800D6B2C; i++) {
        D_800D8FB8[i].a >>= 1;
        if (D_800D8FB8[i].a == 0) {
            D_800D8FB8[i].a = 1;
        }
    }
}
