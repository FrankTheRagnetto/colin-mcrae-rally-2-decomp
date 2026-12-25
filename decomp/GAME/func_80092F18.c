/* car_apply_driver_controls - Turns what the driver is pressing into car commands: engine pull from the throttle, brake force, handbrake, steering angle, gear changes, and the brake and reverse lights. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct {
    u8 p0[0x1B2]; u8 gas, brake; s8 f1B4; u8 p1B5[0x587]; s32 f73C; u8 p740[0x10]; s32 f750; u8 p754[0x1C]; s32 f770[0x1C];
    s32 f7E0; u8 p7E4[8]; s32 f7EC; u8 p7F0[0x2C0]; s16 fAB0; u8 pAB2[2]; s16 fAB4; u8 pAB6[4]; s8 fABA; u8 pABB[3]; s8 fABE, fABF; u8 fAC0; u8 pAC1[3]; s8 fAC4;
    u8 pAC5[0x23]; s32 fAE8; u8 pAEC[2]; s8 fAEE; u8 pAEF; s8 fAF0; u8 pAF1[9]; u8 fAFA, fAFB, fAFC, fAFD, fAFE;
} Car;
extern Car *D_800DB580;
extern s32 D_800DB584;
extern s32 D_800DB588;
s32 math_mul_fixed(s32, s32);
void car_apply_handbrake_cheats(void);
void car_shift_gear_manual(void);
void car_check_gear_too_high(void);
void car_shift_gear_automatic(void);
void car_steer_analogue(s32);
void car_steer_digital(s32);
void car_ramp_digital_throttle(void);
void car_ramp_digital_brake(void);
void car_ramp_handbrake(void);
s32 car_get_damage_record(s32);
static inline s32 fix(s32 v) { return v << 16; }
void car_apply_driver_controls(Car *arg0, s32 arg1) {
    s32 t, d, lim;
    u8 v;
    Car *c;
    D_800DB580 = arg0;
    D_800DB584 = car_get_damage_record(arg0->fABA);
    car_apply_handbrake_cheats();
    if (D_800DB580->fAFC) {
        if (D_800DB580->gas) {
            t = math_mul_fixed(fix(D_800DB580->gas), 0x410);
            if (t > 0x10000) t = 0x10000;
            D_800DB580->f750 = math_mul_fixed(D_800DB580->f73C, t);
        } else D_800DB580->f750 = 0;
    } else car_ramp_digital_throttle();
    if (D_800DB580->f770[D_800DB580->fABE] < 0) D_800DB580->fAF0 = 1;
    else D_800DB580->fAF0 = 0;
    D_800DB580->fAEE = 0;
    c = D_800DB580;
    if (c->fAFE) v = c->gas;
    else v = c->brake;
    if (v) c->fAEE = 1;
    if (D_800DB580->fABF == 0) {
        if (D_800DB580->fAFA) {
            if (D_800DB580->fAC4 > 0) {
                D_800DB580->fAC4--;
                D_800DB580->fABE = 0;
            } else {
                D_800DB580->fAFA = 0;
                D_800DB580->fABE = D_800DB580->fAC0;
            }
        } else if (D_800DB580->fAE8 == 1 && D_800DB580->f1B4) car_shift_gear_manual();
        else if (D_800DB580->fAE8 == 2) car_shift_gear_automatic();
    }
    if (D_800DB580->fAFB) car_steer_analogue(arg1);
    else car_steer_digital(arg1);
    if (D_800DB580->fAFD) {
        if (D_800DB580->brake) {
            t = math_mul_fixed(fix(D_800DB580->brake), 0x410);
            if (t > 0x10000) t = 0x10000;
            if (D_800DB580->fAFE) {
                D_800DB580->f750 = math_mul_fixed(D_800DB580->f73C, t);
                D_800DB580->f7EC = 0;
            } else {
                t = math_mul_fixed(D_800DB580->f7E0, t);
                d = t - D_800DB580->f7EC;
                lim = math_mul_fixed(D_800DB580->f7E0, 0xCCC);
                if (d >= 0 ? d < lim : -d < lim) D_800DB580->f7EC = t;
                else D_800DB580->f7EC += math_mul_fixed(d, 0x23D7);
            }
        } else D_800DB580->f7EC = 0;
    } else {
        car_ramp_digital_brake();
        if (D_800DB580->fAFC && D_800DB580->fAFE) {
            t = math_mul_fixed(fix(D_800DB580->brake), 0x410);
            if (t > 0x10000) t = 0x10000;
            D_800DB580->f750 = math_mul_fixed(D_800DB580->f73C, t);
        }
    }
    car_ramp_handbrake();
    if (D_800DB580->fAE8 == 1) car_check_gear_too_high();
    t = math_mul_fixed(D_800DB580->fAB0 * 5760, 0x20000);
    if (t >= 0 ? t > D_800DB588 : -t > D_800DB588) {
        if (t > 0) t = D_800DB588;
        else t = -D_800DB588;
    }
    D_800DB580->fAB4 = t / 360 >> 4;
}
