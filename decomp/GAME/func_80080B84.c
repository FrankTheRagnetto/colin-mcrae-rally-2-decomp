/* car_set_gear_ratios - Loads one of five gearboxes, from short gears (quick pull, low top speed) to long gears (high top speed); shorter gearboxes also get a touch more engine pull. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x73C]; s32 unk73C; u8 pad740[0x50]; s32 gear[8]; } Car;
extern Car *D_800DB1CC;
s32 math_div_fixed(s32, s32);

void car_set_gear_ratios(u32 arg0) {
    s32 i;

    switch (arg0) {
    case 4:
        D_800DB1CC->gear[0] = 0;
        D_800DB1CC->gear[1] = 0x553F;
        D_800DB1CC->gear[2] = 0x7893;
        D_800DB1CC->gear[3] = 0x9EF9;
        D_800DB1CC->gear[4] = 0xC28F;
        D_800DB1CC->gear[5] = 0xE4DD;
        D_800DB1CC->gear[6] = 0x10AC0;
        D_800DB1CC->gear[7] = -0x553F;
        D_800DB1CC->unk73C += 0x0;
        break;
    case 3:
        D_800DB1CC->gear[0] = 0;
        D_800DB1CC->gear[1] = 0x5374;
        D_800DB1CC->gear[2] = 0x73B6;
        D_800DB1CC->gear[3] = 0x9604;
        D_800DB1CC->gear[4] = 0xB4FD;
        D_800DB1CC->gear[5] = 0xD26E;
        D_800DB1CC->gear[6] = 0xF26E;
        D_800DB1CC->gear[7] = -0x5374;
        D_800DB1CC->unk73C += 0x1EB;
        break;
    case 2:
        D_800DB1CC->gear[0] = 0;
        D_800DB1CC->gear[1] = 0x5168;
        D_800DB1CC->gear[2] = 0x6ED9;
        D_800DB1CC->gear[3] = 0x8D0E;
        D_800DB1CC->gear[4] = 0xA76C;
        D_800DB1CC->gear[5] = 0xC000;
        D_800DB1CC->gear[6] = 0xD9DB;
        D_800DB1CC->gear[7] = -0x5168;
        D_800DB1CC->unk73C += 0x3D7;
        break;
    case 1:
        D_800DB1CC->gear[0] = 0;
        D_800DB1CC->gear[1] = 0x4F9D;
        D_800DB1CC->gear[2] = 0x69FB;
        D_800DB1CC->gear[3] = 0x83D7;
        D_800DB1CC->gear[4] = 0x9999;
        D_800DB1CC->gear[5] = 0xAD4F;
        D_800DB1CC->gear[6] = 0xC189;
        D_800DB1CC->gear[7] = -0x4F9D;
        D_800DB1CC->unk73C += 0x5C2;
        break;
    case 0:
        D_800DB1CC->gear[0] = 0;
        D_800DB1CC->gear[1] = 0x4D91;
        D_800DB1CC->gear[2] = 0x651E;
        D_800DB1CC->gear[3] = 0x7AE1;
        D_800DB1CC->gear[4] = 0x8C08;
        D_800DB1CC->gear[5] = 0x9AE1;
        D_800DB1CC->gear[6] = 0xA8F5;
        D_800DB1CC->gear[7] = -0x4D91;
        D_800DB1CC->unk73C += 0x7AE;
        break;
    }
    for (i = 0; i < 8; i++) {
        D_800DB1CC->gear[i] = math_div_fixed(D_800DB1CC->gear[i], 0x123D7);
    }
}
