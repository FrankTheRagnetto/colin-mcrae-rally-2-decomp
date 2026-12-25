/* car_update_aerials - Every tick, sways the aerials of each car, or breaks them if the car is lying on its roof. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3; //=C
typedef struct {
    u8 p0[0x328];
    V3 v328;
    u8 p1[0x90];
    V3 v3C4;
    u8 p2[0x78];
    V3 v448;
    u8 p3[0x29C];
    s32 *f6F0;
    u8 p4[0x3C6];
    s8 track;
    u8 p5[0x15];
    s8 w0;
    s8 w1;
    s8 w2;
    s8 w3;
    u8 p6[0x1E];
    u8 bAF2;
    u8 p7[0x26];
    u8 bB19;
    u8 p8[0x2];
    u8 bB1C;
    u8 p9[0x3];
} Car;
extern V3 D_800DA484;
extern s32 *D_800DA4C4[];
extern Car *D_800DA540;
extern s32 D_800DA544;
extern s32 D_800DB634[];
extern Car *D_800DE5D0[];
s32 math_mul_fixed(s32, s32);
void math_rotate_vector_inverse(V3 *, V3 *, s32 *);
void math_scale_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 rand(void);
void car_lay_aerial_on_ground(u8);
void car_bend_aerial(u8);
void gfx_get_wind_push(V3 *);

static inline u8 tipped(void) {
    u8 r = 0;

    if (!D_800DA540->bAF2 && D_800DA540->bB19 && math_dot_product(&D_800DA540->v448, &D_800DA540->v328) < -0xCCCC) {
        if (!D_800DA540->w1 || !D_800DA540->w0 || !D_800DA540->w3 || !D_800DA540->w2)
            r = 1;
    }
    return r;
}

static inline void pick(s32 id) {
    D_800DA540 = D_800DE5D0[id];
    D_800DA544 = D_800DB634[id];
}

static inline void shift(V3 *a) {
    V3 b, c;

    math_rotate_vector_inverse(&D_800DA484, &D_800DA540->v3C4, D_800DA540->f6F0);
    math_scale_vector(&b, a, math_mul_fixed(0x4CCC, (rand() & 0x7FFF) * 2) + 0xB333);
    math_rotate_vector_inverse(&c, &b, D_800DA540->f6F0);
    D_800DA484.x -= c.x;
    D_800DA484.y -= c.y;
    D_800DA484.z -= c.z;
}

void car_update_aerials(s16 *arg0, s16 arg1) {
    V3 a;
    s32 i, j;

    gfx_get_wind_push(&a);
    for (i = arg1, i--; i >= 0; i--) {
        pick(arg0[i]);
        if (!D_800DA540->bB1C) {
            if (!tipped()) {
                shift(&a);
                for (j = *D_800DA4C4[D_800DA540->track], j--; j >= 0; j--)
                    car_bend_aerial(j);
            } else {
                for (j = *D_800DA4C4[D_800DA540->track], j--; j >= 0; j--)
                    car_lay_aerial_on_ground(j);
            }
        }
    }
}
