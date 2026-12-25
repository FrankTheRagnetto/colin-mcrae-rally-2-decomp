/* car_compute_digital_steer_step - Decides how much button steering is added this tick, with smaller and smaller additions as the steering gets near its limit. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 pad0[0x1B0];
    union { u16 both; struct { u8 fwd, back; } b; } dir;
    u8 pad1[0x61A];
    s32 unk7CC;
    s32 unk7D0;
    s32 unk7D4;
    s32 unk7D8;
    u8 pad2[0x2E0];
    u8 flags;
} Car;
extern s32 D_800D6EC0;
extern Car *D_800DB580;
extern s32 D_800DB58C;
s32 math_mul_fixed(s32, s32);
void car_read_steering_direction(void);
void car_compute_digital_steer_step(void) {
    s32 v;
    s32 t;
    car_read_steering_direction();
    if (D_800DB580->dir.both == 0) {
        D_800DB58C = 0;
        return;
    }
    v = math_mul_fixed(D_800DB580->unk7D8, D_800D6EC0);
    if (D_800DB580->flags & 2) {
        t = __builtin_abs(D_800DB580->unk7D0);
        t -= 0x10000;
        v = math_mul_fixed(v, math_mul_fixed(t, t));
    }
    v = math_mul_fixed(v, __builtin_abs(D_800DB580->unk7CC));
    if (D_800DB580->dir.b.back) {
        D_800DB58C = -v;
    } else if (D_800DB580->dir.b.fwd) {
        D_800DB58C = v;
    }
}
