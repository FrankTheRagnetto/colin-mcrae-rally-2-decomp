/* car_drive_wheels - Works out the engine's pull from throttle, revs and engine damage, multiplies it by the gear and shares it between front and rear wheels, then runs the tyres. */
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 p0[0x734]; s32 x734, x738; u8 p73C[0xC]; s32 x748, x74C, x750, x754, x758; u8 p75C[8]; s32 x764, x768, x76C;
    s32 ratio[8]; u8 p790[0x74]; s32 x804[4]; u8 p814[0x2AA]; s8 gear; u8 pABF[0x38]; u8 xAF7; u8 pAF8[2]; u8 xAFA;
} Car;
typedef struct { u8 p0[0x404]; s32 x404; } Ctl;
extern Car *D_800DB1CC;
extern Ctl *D_800DB1D0;
s32 math_mul_fixed(s32, s32);
void car_compute_tyre_forces(void);
void car_update_wheel_dig_in(void);

void car_drive_wheels(void) {
    s32 a;
    s32 b;

    if (D_800DB1CC->xAF7 != 0) {
        if (D_800DB1CC->gear != 0) {
            D_800DB1CC->x734 = -D_800DB1CC->x764;
        } else {
            D_800DB1CC->x734 = 0;
        }
    } else if (D_800DB1CC->x758 >= D_800DB1CC->x748) {
        D_800DB1CC->x734 = 0;
    } else if (D_800DB1CC->gear != 0 && D_800DB1CC->xAFA == 1) {
        D_800DB1CC->x734 = math_mul_fixed(D_800DB1CC->x738, math_mul_fixed(D_800DB1CC->x758, D_800DB1CC->x758));
    } else {
        D_800DB1CC->x734 = math_mul_fixed(D_800DB1CC->x750, D_800DB1D0->x404) - math_mul_fixed(D_800DB1CC->x738, math_mul_fixed(D_800DB1CC->x758, D_800DB1CC->x758));
    }
    if (D_800DB1CC->gear != 0 && D_800DB1CC->xAFA == 0) {
        a = math_mul_fixed(D_800DB1CC->x734, D_800DB1CC->ratio[D_800DB1CC->gear]);
        b = math_mul_fixed(a, D_800DB1CC->x768) / 2;
        D_800DB1CC->x804[0] = b;
        D_800DB1CC->x804[1] = b;
        b = a / 2 - b;
        D_800DB1CC->x804[2] = b;
        D_800DB1CC->x804[3] = b;
    } else {
        D_800DB1CC->x804[0] = 0;
        D_800DB1CC->x804[1] = 0;
        D_800DB1CC->x804[2] = 0;
        D_800DB1CC->x804[3] = 0;
    }
    car_compute_tyre_forces();
    car_update_wheel_dig_in();
}
