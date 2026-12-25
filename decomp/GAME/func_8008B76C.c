/* car_split_weight_on_wheels - Shares the car's weight among the four wheels according to how it leans. If one particular body part has been torn off, weight moves to the front wheels as speed rises. */
typedef unsigned char u8; typedef int s32;
typedef struct {
    u8 p0[0x710]; s32 x710; u8 p714[0x18]; s32 x72C; u8 p730[0x8C]; s32 x7BC[4];
    u8 p7CC[0xA0]; s32 x86C[4]; u8 p87C[0x10]; s32 x88C; u8 p890[0xB0]; s32 x940[4];
} Car;
extern Car *D_800DB1CC;
u8 car_is_body_part_lost(Car *, s32);
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);

void car_split_weight_on_wheels(void) {
    s32 i;
    s32 max;
    s32 t;
    s32 q;

    q = D_800DB1CC->x710 / 4;
    max = 0;
    for (i = 0; i < 4; i++) {
        s32 a = D_800DB1CC->x940[i];
        if (a >= 0 ? max < a : max < -a) {
            max = D_800DB1CC->x940[i];
            if (max < 0) max = -max;
        }
    }
    if (max > 0x4000) {
        t = math_div_fixed(0x4000, max);
        for (i = 0; i < 4; i++) {
            D_800DB1CC->x940[i] = math_mul_fixed(D_800DB1CC->x940[i], t);
        }
    }
    for (i = 0; i < 4; i++) {
        D_800DB1CC->x86C[i] = q - math_mul_fixed(D_800DB1CC->x88C, math_mul_fixed(D_800DB1CC->x940[i], 0x40000) + D_800DB1CC->x7BC[i]);
    }
    if (car_is_body_part_lost(D_800DB1CC, 3)) {
        t = math_mul_fixed(D_800DB1CC->x72C, 0x2000);
        if (t > 0x10000) t = 0x10000;
        q = D_800DB1CC->x710 / 2;
        for (i = 0; i < 4; i++) {
            s32 v = 0;
            if (i < 2) v = q;
            D_800DB1CC->x86C[i] += math_mul_fixed(t, v - D_800DB1CC->x86C[i]);
        }
    }
}
