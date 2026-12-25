/* ai_set_rival_tyre_limits - Works out how much force each tyre of a rival car can take, gripping and sliding, from the car's weight and the road surface. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { u8 p0[0x60]; s32 a[4]; u8 p1[0x184 - 0x70]; s32 u184; u8 p2[0x710 - 0x188]; s32 u710; u8 p3[0x864 - 0x714]; s32 u864; u8 p4[0x9F4 - 0x868]; s32 f[4]; s32 g[4]; } G;
extern G *D_800DB1CC;
extern V D_800DB1F8;
s32 math_mul_fixed(s32, s32);

void ai_set_rival_tyre_limits(void) {
    s32 i, k;

    D_800DB1CC->u864 = D_800DB1CC->u710 / 4;
    D_800DB1F8.x = 0;
    D_800DB1F8.y = 0;
    D_800DB1F8.z = 0;
    k = math_mul_fixed(D_800DB1CC->u864 + 0x1E0000, 0x8000);
    D_800DB1CC->g[0] = math_mul_fixed(k, D_800DB1CC->a[2] + D_800DB1CC->u184);
    D_800DB1CC->f[0] = math_mul_fixed(k, D_800DB1CC->a[0] + D_800DB1CC->u184);
    for (i = 1; i < 4; i++) {
        D_800DB1CC->g[i] = D_800DB1CC->g[0];
        D_800DB1CC->f[i] = D_800DB1CC->f[0];
    }
}
