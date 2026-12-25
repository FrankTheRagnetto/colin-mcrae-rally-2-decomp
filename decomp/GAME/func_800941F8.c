/* car_compute_steering_lock - Works out how far the front wheels may turn right now: the full angle when slow, less and less as the car goes faster, never below 30 percent of it. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct {
    u8 pad0[0x31C]; Vec unk31C; u8 pad328[0x9C]; Vec unk3C4; u8 pad3D0[0x40C]; s32 unk7DC;
    u8 pad7E0[0x2D6]; s16 unkAB6; u8 padAB8[4]; u8 unkABC;
} Car;
extern Car *D_800DB580;
extern s32 D_800DB588;
s32 math_dot_product();
s32 math_mul_fixed();

#define ABS(x) ((x) < 0 ? -(x) : (x))

void car_compute_steering_lock(void) {
    s32 k;

    if (D_800DB580->unkABC & 1) {
        k = math_mul_fixed(ABS(math_dot_product(&D_800DB580->unk3C4, &D_800DB580->unk31C)), D_800DB580->unk7DC);
        if (k > 0xB332) {
            k = 0xB333;
        }
        D_800DB588 = math_mul_fixed(0x10000 - k, D_800DB580->unkAB6) * 0x1680;
    } else {
        D_800DB588 = D_800DB580->unkAB6 * 0x1680;
    }
}
