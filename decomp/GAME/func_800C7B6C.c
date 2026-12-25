/* hud_update_speed_and_revs - Prepares the speedometer, rev counter and gear indicator for one player: smooths the numbers, trembles the needle at idle and slides the gear mark. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { u8 pad0[0x748]; s32 unk748; u8 pad74C[0x14]; s32 unk760; u8 pad764[0x35A]; s8 gear; u8 padABF[0x29]; s32 unkAE8; } Car;
typedef struct { u8 pad0[4]; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern Car *D_800DE5D0[];
extern s32 D_800E23EC[];
extern s32 D_800E23F8[];
extern s32 D_800E2400[];
extern s32 D_800E2408[];
extern s32 D_800E2410[];
extern s32 D_800E2428[];
extern s32 D_800E2440[];
extern s32 D_800E2448[];
extern s32 D_800E246C[];
extern s32 D_800E2478[];
#define V v
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
u8 hud_is_speed_in_mph(void);
s32 rand(void);
s32 car_get_wheel_speed(Car *, s32, s32);

void hud_update_speed_and_revs(s32 arg0) {
    s32 t, y, d, m, v;
    s32 *p; Car *c; s32 g, k;

    if (arg0 < 2) {
        if (D_800E2428[arg0] > 0) D_800E2428[arg0]--;
        D_800E246C[arg0] = *(p = &D_800E2410[arg0]);
        D_800E2440[arg0] = D_800E23F8[arg0];
        D_800E23EC[arg0] = D_800DE5D0[arg0]->gear;
        if (hud_is_speed_in_mph()) { g = 0; c = D_800DE5D0[arg0]; k = 0; } else { k = 1; g = 0; c = D_800DE5D0[arg0]; }
        V = car_get_wheel_speed(c, g, k);
        *p = math_mul_fixed(0x9999, V) + math_mul_fixed(0x6666, *p);
        t = math_mul_fixed(0x9999, math_div_fixed(D_800DE5D0[arg0]->unk760, D_800DE5D0[arg0]->unk748)) + math_mul_fixed(0x6666, D_800E23F8[arg0]); D_800E23F8[arg0] = t;
        if (D_800DE5D0[arg0]->unkAE8 != 1) {
            if (D_800E2410[arg0] < 0x10000) {
                if (D_800E2408[arg0] >= 6) {
                    if (t < 0x1EB8) {
                        D_800E23F8[arg0] = math_mul_fixed((rand() & 0x7FFF) * 2, 0x7AE) + 0x170A;
                    }
                } else {
                    D_800E2408[arg0]++;
                }
            } else {
                D_800E2408[arg0] = 0;
            }
        } else {
            if (D_800E2410[arg0] < 0x10000) {
                if (D_800E2408[arg0] >= 6) {
                    if (t < 0x1EB8) {
                        D_800E23F8[arg0] = math_mul_fixed((rand() & 0x7FFF) * 2, 0x7AE) + 0x170A;
                    }
                } else {
                    D_800E2408[arg0]++;
                }
            } else {
                D_800E2408[arg0] = 0;
            }
        }
        if (D_800E23F8[arg0] < 0x147A) {
            D_800E23F8[arg0] = math_mul_fixed((rand() & 0x7FFF) * 2, 0x28F) + 0x11EB;
        }
        D_800E2410[arg0] = ABS(D_800E2410[arg0]);
        if (D_800E23EC[arg0] == 7) {
            D_800E23EC[arg0] = 0;
        } else {
            D_800E23EC[arg0]++;
        }
        y = math_mul_fixed(D_80049A00->h << 16, 0xB19A - D_800E23EC[arg0] * 0xAE1) >> 16;
        if (D_800E2400[arg0] == -1) D_800E2400[arg0] = y;
        D_800E2478[arg0] = D_800E2400[arg0];
        d = y - D_800E2400[arg0];
        m = math_mul_fixed(D_80049A00->h << 16, 0x2D7) >> 16;
        if (d > m) d = m;
        if (d < -m) d = -m;
        D_800E2400[arg0] += d;
        if (D_800E23EC[arg0] != D_800E2448[arg0]) {
            if (D_800E2428[arg0] == 0) D_800E2428[arg0] = 6;
            D_800E2448[arg0] = D_800E23EC[arg0];
        }
    }
}
