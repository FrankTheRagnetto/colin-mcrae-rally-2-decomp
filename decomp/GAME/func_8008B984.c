/* car_wobble_damaged_wheels - Makes damaged wheels wobble: each one turns with the car's speed and swings off centre by an amount that grows with its damage. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 a, b; } P;
typedef struct { u8 p0[0x6B8]; P f[4]; u8 p1[0x814 - 0x6D8]; s32 v[4]; u8 p2[0xAA8 - 0x824]; s16 ang[4]; } Car;
typedef struct { u8 p0[0x240]; s32 load[4]; } Car2;
extern s16 D_80013140[];
extern Car *D_800DB1CC;
extern Car2 *D_800DB1D0;
s32 math_mul_fixed(s32, s32);

void car_wobble_damaged_wheels(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if ((D_800DB1CC->v[i] < 0 ? -D_800DB1CC->v[i] : D_800DB1CC->v[i]) > 0x10000) {
            if (D_800DB1CC->v[i] > 0) {
                D_800DB1CC->ang[i] -= math_mul_fixed(0x10000, 0x28B);
            } else {
                D_800DB1CC->ang[i] += math_mul_fixed(0x10000, 0x28B);
            }
        } else {
            D_800DB1CC->ang[i] -= math_mul_fixed(D_800DB1CC->v[i], 0x28B);
        }
        if (D_800DB1D0->load[i] > 0) {
            D_800DB1CC->f[i].a = math_mul_fixed(D_80013140[D_800DB1CC->ang[i] & 0xFFF] * 4, math_mul_fixed(D_800DB1D0->load[i], 0xA3D));
            D_800DB1CC->f[i].b = math_mul_fixed(-(D_80013140[(D_800DB1CC->ang[i] + 0x400) & 0xFFF] * 4), math_mul_fixed(D_800DB1D0->load[i], 0xA3D));
        } else {
            D_800DB1CC->f[i].b = 0;
            D_800DB1CC->f[i].a = 0;
        }
    }
}
