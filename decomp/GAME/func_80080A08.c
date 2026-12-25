/* car_set_suspension - Turns the suspension choice made before the stage (0 to 100) into the car's numbers: how stiffly the body resists leaning, how high it sits and how much of the bumps it feels. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct {
    u8 pad0[0x710]; s32 unk710; u8 pad714[0x178]; s32 unk88C; u8 pad890[0x90]; s32 unk920[4]; s32 unk930[4];
    u8 pad940[0x20]; s32 unk960; s32 unk964; s32 unk968; s32 unk96C; u8 pad970[0x20]; s32 unk990[4]; s32 unk9A0[4]; s32 unk9B0;
} Car;
extern Car *D_800DB1CC;
u8 race_is_cheat_on(s32);
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);

void car_set_suspension(s32 arg0) {
    s32 a;
    s32 b;
    s32 i;

    if (race_is_cheat_on(6) != 0) {
        arg0 = -0x6666;
    }
    D_800DB1CC->unk960 = math_mul_fixed(arg0, 0x6666) + 0x9999;
    D_800DB1CC->unk964 = math_mul_fixed(arg0, 0x3333) + 0x6666;
    a = math_mul_fixed(arg0, -0x1AAAA) + 0x50000;
    b = math_mul_fixed(arg0, -0x1999) + 0x3333;
    D_800DB1CC->unk88C = D_800DB1CC->unk710 / 8;
    D_800DB1CC->unk968 = math_reciprocal_fixed(b);
    D_800DB1CC->unk96C = math_reciprocal_fixed(a);
    for (i = 0; i < 4; i++) {
        D_800DB1CC->unk990[i] = 0x4CCC;
        D_800DB1CC->unk9A0[i] = math_mul_fixed(arg0, 0x5999) + 0x4000;
        D_800DB1CC->unk930[i] = math_mul_fixed(0x1999, 0x10000 - arg0);
        D_800DB1CC->unk920[i] = math_mul_fixed(arg0, 0x8000) + 0x8000;
    }
    D_800DB1CC->unk9B0 = -0x1999;
}
