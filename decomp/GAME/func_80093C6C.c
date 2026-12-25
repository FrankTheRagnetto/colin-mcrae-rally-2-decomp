/* car_steer_analogue - Turns the front wheels for a stick or wheel: the wheels follow the stick, closing a share of the gap each tick, with one share for turning in and another for returning to centre. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 p0[0x1B0]; u8 b0, b1; u8 p1[0x7B0 - 0x1B2]; s32 back, fwd; u8 p2[0xAB0 - 0x7B8]; s16 steer, steer2; } Car;
extern Car *D_800DB580;
extern s32 D_800DB588;
s32 math_mul_fixed(s32, s32);
void car_compute_steering_lock(void);

void car_steer_analogue(void) {
    s32 back = D_800DB580->back;
    s32 fwd = D_800DB580->fwd;
    s32 a, b;
    s16 d, t;

    a = math_mul_fixed(D_800DB580->b1 << 16, 0x410);
    if (a > 0x10000) a = 0x10000;
    b = math_mul_fixed(D_800DB580->b0 << 16, 0x410);
    if (b > 0x10000) b = 0x10000;
    a -= b;
    car_compute_steering_lock();
    if (a < -0x10000) a = -0x10000;
    else if (a > 0x10000) a = 0x10000;
    if (a == 0) t = 0;
    else t = (math_mul_fixed(D_800DB588, a) / 360) >> 4;
    b = (u16)D_800DB580->steer;
    d = b - t;
    if (d > 0x800) d = 0x1000 - d;
    if (d <= -0x20 || d >= 0x20) {
        if ((s16)b == 0) {
            d = (math_mul_fixed(d * 5760, back) / 360) >> 4;
        } else if ((s16)b > 0) {
            if (d < 0) d = (math_mul_fixed(d * 5760, back) / 360) >> 4;
            else d = (math_mul_fixed(d * 5760, fwd) / 360) >> 4;
        } else {
            if (d > 0) d = (math_mul_fixed(d * 5760, back) / 360) >> 4;
            else d = (math_mul_fixed(d * 5760, fwd) / 360) >> 4;
        }
    }
    D_800DB580->steer -= d;
    D_800DB580->steer2 = D_800DB580->steer;
}
