/* car_ramp_digital_brake - Turns an on/off brake button into a smooth push: braking climbs to full strength over about 20 ticks and stops at once when released. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct {
    u8 p0[0x1B3]; u8 on; u8 p1[0x7E0 - 0x1B4]; s32 top; s32 x7E4; s32 step; s32 out; s32 t; u8 p2[0xAFE - 0x7F4]; u8 off;
} Car;
extern s16 D_80013140[];
extern Car *D_800DB580;
s32 math_mul_fixed(s32, s32);

void car_ramp_digital_brake(void) {
    s32 a;

    if (D_800DB580->on != 0 && D_800DB580->off == 0) {
        D_800DB580->t += D_800DB580->step;
        if (D_800DB580->t > 0x10000) {
            D_800DB580->t = 0x10000;
            D_800DB580->out = D_800DB580->top;
        } else {
            a = math_mul_fixed(D_800DB580->t, 0x5A0000) / 360;
            D_800DB580->out = math_mul_fixed(D_800DB580->top, D_80013140[(a >> 4) & 0xFFF] * 4);
        }
    } else {
        D_800DB580->t = 0;
        D_800DB580->out = 0;
    }
}
