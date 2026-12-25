/* car_read_steering_direction - Notes which way the steering buttons are pressed: full one way, full the other, or none. */
typedef int s32; typedef unsigned char u8;
typedef struct { u8 p0[0x1B0]; u8 a; u8 b; u8 p1[0x61A]; s32 v; } S;
extern S *D_800DB580;

void car_read_steering_direction(void) {
    if (D_800DB580->a) {
        if (D_800DB580->v < 0) {
            D_800DB580->v = 0;
        }
        D_800DB580->v += 0x10000;
        if (D_800DB580->v > 0x10000) {
            D_800DB580->v = 0x10000;
        }
    } else if (D_800DB580->b) {
        if (D_800DB580->v > 0) {
            D_800DB580->v = 0;
        }
        D_800DB580->v += -0x10000;
        if (D_800DB580->v < -0x10000) {
            D_800DB580->v = -0x10000;
        }
    } else {
        D_800DB580->v = 0;
    }
}
