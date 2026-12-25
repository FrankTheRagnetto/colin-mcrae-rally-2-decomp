/* car_follow_ground_with_wheels - Lets each wheel reach down to the ground, works out how unevenly the four wheels are loaded, shakes them on rough surfaces, then moves the suspension. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 k0, k1; s32 pad[7]; } Spring;
typedef struct {
    u8 pad0[0x7C]; Spring sp[4]; u8 pad10C[0x138]; V3 w[4]; u8 pad274[0xB4]; V3 m1; u8 pad334[0xB4]; V3 v[4]; u8 pad418[0x30]; V3 up;
    u8 pad454[0x2D8]; s32 spd; u8 pad730[0x8C]; s32 load[4]; u8 pad7CC[0xC4]; s32 h[4]; u8 pad8A0[0x3C]; s32 s8DC[4], s8EC[4], s8FC[4];
    s32 drop; u8 pad910[0x58]; s32 k968; u8 pad96C[0x44]; s32 lim; u8 pad9B4[0x118]; s8 bACC[4]; u8 padAD0[0x26]; u8 bAF6; u8 padAF7[0x22]; u8 bB19;
} Car;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
s32 math_dot_product(V3 *, V3 *);
void car_update_suspension(void);
#define C D_800DB1CC
#define ABS(v) ((v) < 0 ? -(v) : (v))

void car_follow_ground_with_wheels(void) {
    s32 d[4];
    s32 i, sum, t, max, n;

    sum = 0;
    max = math_dot_product(&C->m1, &C->up);
    if (max > 0xCCCC) {
        max = math_reciprocal_fixed(max);
        for (i = 0; i < 4; i++) {
            d[i] = math_mul_fixed(-math_mul_fixed(C->w[i].y - C->h[i], C->up.y), max);
            sum += d[i];
            t = C->h[i] - C->w[i].y;
            t -= C->drop;
             if (t < 0) {
                if (t < C->lim) C->s8DC[i] = C->lim;
                else C->s8DC[i] = t;
            } else {
                C->s8DC[i] = 0;
            }
        }
        sum = sum / 4;
        max = 0;
        for (i = 0; i < 4; i++) {
            C->load[i] = math_mul_fixed(d[i] - sum, C->k968);
            if (max < ABS(C->load[i])) max = ABS(C->load[i]);
        }
        if (max > 0x10000) {
            max = math_reciprocal_fixed(max);
            for (i = 0; i < 4; i++) C->load[i] = math_mul_fixed(C->load[i], max);
        }
    } else {
        for (i = 0; i < 4; i++) {
            C->s8DC[i] = 0;
            C->load[i] = 0;
        }
    }
    if (C->bB19 != 0) {
        for (i = 0; i < 4; i++) {
            C->s8EC[i] = 0;
            C->s8FC[i] = 0;
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (C->sp[i].k0 > 0 && C->bACC[i] == 0 && C->bAF6 != 0) {
                max = C->spd - math_dot_product(&C->v[i], &C->up);
                if (max > 0x10000) max = 0x10000;
                else if (max < 0xCCC) max = 0;
                if (C->s8FC[i] <= 0) {
                    if (C->s8EC[i] == 0) {
                        t = ABS(ABS(C->w[i].x) - ABS(C->w[i].z));
                        t %= 1025;
                        C->s8EC[i] = math_mul_fixed(math_mul_fixed(t << 6, max), C->sp[i].k0);
                     } else {
                        C->s8EC[i] = 0;
                        t = ABS(ABS(C->w[i].x) - ABS(C->w[i].z));
                        t %= 513;
                        C->s8FC[i] = math_mul_fixed(math_mul_fixed(t << 7, 0x320000), C->sp[i].k1);
                     }
                } else {
                    C->s8FC[i] -= max;
                    if (C->s8FC[i] < 0) C->s8FC[i] = 0;
                }
            } else {
                C->s8EC[i] = 0;
                C->s8FC[i] = 0;
            }
        }
    }
    car_update_suspension();
}
