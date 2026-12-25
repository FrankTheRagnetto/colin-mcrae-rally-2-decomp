/* car_ramp_digital_throttle - Turns an on/off throttle button into a smooth push: engine force climbs to full over about 20 ticks and drops twice as fast when released. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct {
    u8 p0[0x1B2]; u8 f1B2, f1B3; u8 p1[0x73C - 0x1B4];
    s32 f73C, f740, f744, f748, f74C, f750, f754; u8 p2[0xAFE - 0x758]; u8 fAFE;
} Car;
extern s16 D_80013140[];
extern Car *D_800DB580;
s32 math_mul_fixed(s32, s32);

static inline s32 sine(s32 a) {
    a = (a / 360) >> 4;
    return D_80013140[a & 0xFFF] * 4;
}

void car_ramp_digital_throttle(void) {
    if (D_800DB580->f1B2 != 0 || (D_800DB580->fAFE != 0 && D_800DB580->f1B3 != 0)) {
        D_800DB580->f754 += D_800DB580->f744;
        if (D_800DB580->f754 > 0x10000) {
            D_800DB580->f754 = 0x10000;
            D_800DB580->f750 = D_800DB580->f73C;
        } else {
            D_800DB580->f750 = math_mul_fixed(D_800DB580->f73C, sine(math_mul_fixed(D_800DB580->f754, 0x5A0000)));
        }
    } else {
        D_800DB580->f754 -= math_mul_fixed(D_800DB580->f744, 0x20000);
        if (D_800DB580->f754 < 0) {
            D_800DB580->f754 = 0;
            D_800DB580->f750 = 0;
        } else {
            D_800DB580->f750 = math_mul_fixed(D_800DB580->f73C, sine(math_mul_fixed(D_800DB580->f754, 0x5A0000)));
        }
        if (D_800DB580->f750 != 0 && D_800DB580->fAFE == 0) {
            D_800DB580->f1B2 = 0x3F;
        }
    }
}
