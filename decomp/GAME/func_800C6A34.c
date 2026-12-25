/* snd_set_tyre_sound_volumes - Sets how loud the rolling, sliding and wheelspin sounds of a car are, from its speed, how much each wheel slips, the pedals and the blend between two road surfaces. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x1B2]; u8 b1B2, b1B3, b1B4, b1B5; u8 pad1B6[0x576]; s32 spd; u8 pad730[0xE4]; s32 w[4]; } Car;
typedef struct { u8 pad0[0x18]; s16 mode; u8 pad1A[2]; s32 ch[8]; u8 pad3C[0x6C]; s32 gear; s32 rpm; u8 quiet; u8 padB1[3]; } Snd;
extern Car *D_800DE5D0[];
extern s32 D_800E1D88;
extern s32 D_800E1D98[], D_800E1DB8[], D_800E1E98[], D_800E1EB8[], D_800E1ED8[], D_800E1EF8[], D_800E1F18[], D_800E1F38[], D_800E1F58[];
extern s32 D_800E1DD8[][4], D_800E1E38[][4];
extern Snd D_800E1FA8[];
extern s32 D_800E23E0, D_800E23E4;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void snd_set_effect_volume(s32, s32);
void snd_set_effect_pitch(s32, s32);
u8 snd_is_playing(s32);
s32 race_get_stopwatch(s32);
s32 snd_get_distance_volume(s32, s32);
u8 snd_is_simple_mix(void);
s32 car_get_wheel_slide(s32, s32);
s32 car_get_wheel_long_slip(s32, s32);
#define VOL(c, v) if (snd_is_playing(c)) snd_set_effect_volume(c, math_mul_fixed(snd_get_distance_volume(p, arg1), math_mul_fixed(D_800E1D88, v)))
#define STEP(a, b, up) { s32 d = a[p] - b[p]; if (d > up) a[p] = b[p] + up; else if (d < -0xCCC) a[p] = b[p] - 0xCCC; }
#define SPEED(c) (math_mul_fixed((c)->spd, 0x431168) >> 16)

#define S1(a, b, up) d = a[p] - b[p]; if (d > up) a[p] = b[p] + up; else if (d < -0xCCC) a[p] = b[p] - 0xCCC

void snd_set_tyre_sound_volumes(s32 p, s32 arg1) {
    s32 k[4];
    s32 frac;
    Snd *s;
    s32 spd, sum;
    s32 *ch;
    Car *c;
    s32 i, v, a, b, t, q, d;
    u32 j;

    v = SPEED(D_800DE5D0[p]);
    if (v < 0) v = 0;
    if (v > 0x78) v = 0x78;
    frac = math_div_fixed(v << 16, 0x780000);
    s = &D_800E1FA8[p];
    ch = D_800E1FA8[p].ch;
    c = D_800DE5D0[p];
    sum = 0;
    for (i = 0; i < 4; i++) {
        k[i] = math_div_fixed(c->w[0] < 0 ? -c->w[0] : c->w[0], 0xA0000);
        if (k[i] > 0x10000) k[i] = 0x10000;
        k[i] = 0x10000 - k[i];
        sum += k[i];
    }
    sum = math_div_fixed(sum, 0x40000);
    spd = SPEED(c);
    D_800E23E0 = 0;
    D_800E1F58[p] = 0;
    for (j = 0; j < 4; j++) {
        D_800E1DD8[p][j] = car_get_wheel_slide(p, j);
        D_800E1E38[p][j] = car_get_wheel_long_slip(p, j);
        if (D_800E1DD8[p][j] > D_800E1F58[p]) D_800E1F58[p] = D_800E1DD8[p][j];
        if (D_800E1E38[p][j] > D_800E23E0) D_800E23E0 = D_800E1E38[p][j];
    }
    if (s->gear == 0x19) {
        a = 0x10000;
        b = 0;
    } else {
        a = math_div_fixed(race_get_stopwatch(p) - s->rpm, 0x320000);
        b = 0x10000 - a;
    }
    D_800E1ED8[p] = math_mul_fixed(a, frac);
    D_800E1EF8[p] = math_mul_fixed(b, frac);
    D_800E1F18[p] = math_mul_fixed(a, D_800E1F58[p]);
    D_800E1F38[p] = math_mul_fixed(b, D_800E1F58[p]);
    D_800E1ED8[p] += D_800E1F58[p];
    D_800E1EF8[p] += D_800E1F58[p];
    S1(D_800E1F18, D_800E1D98, 0xC000);
    S1(D_800E1F38, D_800E1DB8, 0xC000);
    S1(D_800E1ED8, D_800E1E98, 0xCCC);
    STEP(D_800E1EF8, D_800E1EB8, 0xCCC);
    D_800E23E0 = math_mul_fixed(D_800E23E0, 0x20000);
    if (D_800E23E0 > 0x10000) D_800E23E0 = 0x10000;
    if (s->mode == 0x19) {
        if (c->b1B2 && spd < 0x32) {
            { s32 z = D_800E23E0; D_800E1ED8[p] = z; D_800E1EF8[p] = z; D_800E1F18[p] = z; D_800E1F38[p] = z; }
            D_800E1DD8[p][0] = math_mul_fixed(D_800E1DD8[p][0], 0x10000 - D_800E23E0);
            D_800E1DD8[p][1] = math_mul_fixed(D_800E1DD8[p][1], 0x10000 - D_800E23E0);
            D_800E1DD8[p][2] = math_mul_fixed(D_800E1DD8[p][2], 0x10000 - D_800E23E0);
            D_800E1DD8[p][3] = math_mul_fixed(D_800E1DD8[p][3], 0x10000 - D_800E23E0);
        } else if (s->quiet) {
            D_800E1ED8[p] = 0; D_800E1EF8[p] = 0; D_800E1F18[p] = 0; D_800E1F38[p] = 0;
        } else {
            if (c->w[0] < 0xA0000 && c->w[1] < 0xA0000 && c->w[2] < 0xA0000 && c->w[3] < 0xA0000 && (c->b1B5 || c->b1B3) && SPEED(c) > 5) {
                D_800E1ED8[p] = 0x20000; D_800E1EF8[p] = 0x20000; D_800E1F18[p] = 0x20000; D_800E1F38[p] = 0x20000;
                D_800E1DD8[p][3] = D_800E1DD8[p][2] = D_800E1DD8[p][1] = D_800E1DD8[p][0] = 0x10000 - sum;
            } else {
                D_800E1ED8[p] = 0; D_800E1EF8[p] = 0; D_800E1F18[p] = 0; D_800E1F38[p] = 0;
            }
            q = SPEED(c);
            if (q >= 0 && q < 0x32) D_800E23E4 = 0x3C00 - (0x32 - q) * 0x500 / 50;
            else D_800E23E4 = 0x3C00;
            snd_set_effect_pitch(ch[4], D_800E23E4);
        }
    }
    if (D_800E1ED8[p] > 0x10000) D_800E1ED8[p] = 0x10000;
    if (D_800E1EF8[p] > 0x10000) D_800E1EF8[p] = 0x10000;
    VOL(ch[4], D_800E1ED8[p]);
    VOL(ch[5], D_800E1EF8[p]);
    VOL(ch[6], D_800E1F18[p]);
    VOL(ch[7], D_800E1F38[p]);
    if (snd_is_simple_mix()) {
        t = 0;
        for (i = 0; i < 4; i++) t += D_800E1DD8[p][i];
        if (t > 0x10000) t = 0x10000;
        VOL(ch[0], t);
    } else {
        VOL(ch[0], D_800E1DD8[p][0]);
        VOL(ch[1], D_800E1DD8[p][1]);
        VOL(ch[2], D_800E1DD8[p][2]);
        VOL(ch[3], D_800E1DD8[p][3]);
    }
    D_800E1D98[p] = D_800E1F18[p];
    D_800E1DB8[p] = D_800E1F38[p];
    D_800E1E98[p] = D_800E1ED8[p];
    D_800E1EB8[p] = D_800E1EF8[p];
}
