/* car_shift_gear_manual - Manual gearbox: goes up or down one gear when the player asks, through neutral to reverse. A badly damaged gearbox changes slowly and can sometimes jump a gear. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct {
    u8 p0[0x1B4]; s8 req; u8 p1[0x244 - 0x1B5]; s32 x, y, z; u8 p2[0xABE - 0x250];
    s8 gear; u8 pABF; s8 next; u8 p3[3]; u8 timer; u8 p4[0xAFA - 0xAC5]; s8 shifting;
} Car;
typedef struct { u8 p0[0x278]; s32 rate; u8 p1[0x468 - 0x27C]; u8 delay; } Setup;
extern Car *D_800DB580;
extern Setup *D_800DB584;
s32 math_mul_fixed(s32, s32);
#define ABS(x) ((x) < 0 ? -(x) : (x))

void car_shift_gear_manual(void) {
    s32 v, t, d;

    if (D_800DB580->req == 1) {
        if (D_800DB580->gear < 6) {
            D_800DB580->next = D_800DB580->gear + 1;
            D_800DB580->timer = D_800DB584->delay;
            if (D_800DB584->rate > 0xB333) {
                v = math_mul_fixed(D_800DB584->rate - 0xB333, 0x3553F);
                if (v > 0x10000) {
                    v = 0x10000;
                } else if (v < 0) {
                    v = 0;
                }
                v = math_mul_fixed(v, 0x4CCC);
                d = ABS(ABS(D_800DB580->x) - ABS(D_800DB580->z));
                d = d % 1025;
                d <<= 6;
                if (d < v) {
                    if (D_800DB580->next < 6) {
                        D_800DB580->next++;
                    }
                }
            }
            D_800DB580->shifting = 1;
        } else if (D_800DB580->gear == 7) {
            D_800DB580->next = 0;
            D_800DB580->shifting = 1;
            D_800DB580->timer = D_800DB584->delay;
        }
    } else if (D_800DB580->req == -1) {
        if (D_800DB580->gear < 7) {
            D_800DB580->next = D_800DB580->gear - 1;
            D_800DB580->shifting = 1;
            D_800DB580->timer = D_800DB584->delay;
            if (D_800DB580->next < 0) {
                D_800DB580->next = 7;
            }
        }
    }
}
