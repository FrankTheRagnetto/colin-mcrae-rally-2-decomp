/* car_apply_damage_to_parts - Turns area damage into worn components and their effects: less engine power, weaker brakes, steering that wanders, slower gear changes, shifted power split and lopsided suspension. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 pad0[0x21C];
    s32 in[9];      /* 0x21C */
    s32 w[34];      /* 0x240 */
    s32 mul[34];    /* 0x2C8 */
    s32 add[34];    /* 0x350 */
    s32 out[5];
    s32 out2[4];
    s32 out3[27];
    s8 unk468;
    u8 pad469[0x1B];
} Ai;
typedef struct {
    u8 pad0[0x768];
    s32 unk768;
    s32 unk76C;
    u8 pad770[0x34A];
    s8 unkABA;
    u8 padABB[0x32];
    u8 unkAED;
    u8 padAEE[0xA];
    u8 unkAF8;
    u8 unkAF9;
} Car;
extern Ai *D_800D6F60;
s32 math_mul_fixed(s32, s32);
s32 car_measure_body_dents(Car *, Ai *);
u8 car_is_body_part_lost(Car *, s32);

void car_apply_damage_to_parts(Car *car) {
    Ai *p;
    s32 i;
    s32 v;

    p = &D_800D6F60[car->unkABA];
    if (car->unkAED != 0) {
        p->w[0] = p->in[6];
        p->w[1] = p->in[0];
        p->w[2] = p->in[8];
        p->w[3] = p->in[2];
        p->w[5] = p->in[0];
        p->w[4] = p->in[6];
        p->w[6] = p->in[6];
        p->w[7] = p->in[0];
        p->w[8] = p->in[8];
        p->w[9] = p->in[2];
        p->w[10] = p->in[6];
        p->w[11] = p->in[0];
        p->w[12] = p->in[8];
        p->w[13] = p->in[2];
        p->w[14] = p->in[3];
        p->w[15] = p->in[3];
        p->w[16] = math_mul_fixed(p->in[3] + (p->in[4] + p->in[5]), 0x5553);
        p->w[17] = 0;
        p->w[18] = p->in[5];
        p->w[19] = p->in[3];
        p->w[20] = p->in[5];
        p->w[21] = p->in[5];
        p->w[22] = p->in[3];
        p->w[23] = p->in[3];
        p->w[24] = p->in[5];
        p->w[25] = math_mul_fixed(p->in[3] + (p->in[4] + p->in[5]), 0x5553);
        p->w[26] = p->in[3];
        p->w[27] = p->in[5];
        p->w[28] = p->in[7];
        p->w[29] = p->in[1];
        p->w[30] = p->in[8];
        p->w[31] = p->in[2];
        p->w[32] = p->in[6];
        p->w[33] = p->in[0];
        if (car->unkAF8 == 0) {
            p->w[15] = 0;
        }
        if (car->unkAF9 == 0) {
            p->w[16] = 0;
        }
        for (i = 0; i < 34; i++) {
            p->w[i] = math_mul_fixed(p->w[i], p->mul[i]);
            p->w[i] += p->add[i];
            if (p->w[i] > 0x10000) {
                p->w[i] = 0x10000;
            }
        }
        p->out3[2] = 0x10000 - (math_mul_fixed(p->w[25], 0x2666) + (math_mul_fixed(p->w[15], 0x1333) + math_mul_fixed(p->w[24], 0x666)));
        p->out[1] = math_mul_fixed(p->w[6], math_mul_fixed(0x3333, -0x10000));
        p->out[2] = math_mul_fixed(p->w[7], math_mul_fixed(0x3333, -0x10000));
        p->out[3] = math_mul_fixed(p->w[8], math_mul_fixed(0x3333, 0x8000));
        p->out[4] = math_mul_fixed(p->w[9], math_mul_fixed(0x3333, -0x8000));
        p->out[0] = math_mul_fixed(p->w[4] * 2, 0x8000);
        p->out[0] = math_mul_fixed(p->out[0], 0xA0000);
        p->out3[0] = 0x10000 - math_mul_fixed(math_mul_fixed(p->w[11] + p->w[10], 0x8000), 0x3333);
        p->out3[1] = 0x10000 - math_mul_fixed(math_mul_fixed(p->w[13] + p->w[12], 0x8000), 0x3333);
        for (i = 0; i < 4; i++) {
            p->out2[i] = math_mul_fixed(p->w[i], 0xCCC);
        }
        if (car->unk76C != 0x10000 && car->unk76C != 0) {
            car->unk768 = car->unk76C + math_mul_fixed(0x8000, p->w[16]);
            if (car->unk768 > 0x10000) {
                car->unk768 = 0x10000;
            }
        }
        p->unk468 = math_mul_fixed(p->w[14], 0xF0000) >> 16;
        v = car_measure_body_dents(car, p);
        p->out3[3] = math_mul_fixed(0x4000, v);
        if (car_is_body_part_lost(car, 3)) {
            p->out3[3] -= 0x3333;
        }
        p->w[17] = v;
        if (v > 0x10000) {
            p->w[17] = 0x10000;
        }
    }
}
