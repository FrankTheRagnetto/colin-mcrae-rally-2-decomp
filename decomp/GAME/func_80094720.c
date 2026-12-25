/* car_ramp_handbrake - Applies the handbrake smoothly: its force climbs to full over about 10 ticks and vanishes as soon as the button is released. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p0[0x1B5]; u8 on; u8 p1[0x7F4 - 0x1B6]; s32 step, a, b, t; } O;
extern s16 D_80013140[];
extern O *D_800DB580;
s32 math_mul_fixed(s32, s32);

void car_ramp_handbrake(void) {
    s32 i;

    if (D_800DB580->on != 0) {
        D_800DB580->t += D_800DB580->step;
        if (D_800DB580->t > 0x10000) {
            D_800DB580->t = 0x10000;
            D_800DB580->b = D_800DB580->a;
        } else {
            i = math_mul_fixed(D_800DB580->t, 0x5A0000) / 360;
            D_800DB580->b = math_mul_fixed(D_800DB580->a, D_80013140[(i >> 4) & 0xFFF] * 4);
        }
    } else {
        D_800DB580->t = 0;
        D_800DB580->b = 0;
    }
}
