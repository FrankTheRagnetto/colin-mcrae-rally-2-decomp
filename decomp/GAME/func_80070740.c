/* car_compute_panel_flutter - Works out how much loose body panels rattle: more with speed, varying with where the car is on the road, and never jumping suddenly. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 pad[0x2A4]; s32 unk2A4; s32 unk2A8; s32 unk2AC; u8 pad2[0x47C]; s32 unk72C; u8 pad3[0x38A]; s8 unkABA; } C;
extern s32 D_800D6EC0;
extern s32 D_800DA524[];
extern s16 D_800DA53C;
extern C *D_800DA540;
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);

void car_compute_panel_flutter(void) {
    s32 v, r, max, a, d;

    v = math_mul_fixed(D_800DA540->unk72C, math_reciprocal_fixed(0x18000));
    if (v > 0x10000) {
        v = 0x10000;
    }
    max = math_mul_fixed(math_mul_fixed(v, D_800D6EC0), 0xF5C);
    v = math_mul_fixed(math_mul_fixed(v, D_800D6EC0), 0x3333);
    a = D_800DA540->unk2A4 + D_800DA540->unk2AC;
    if (a < 0) {
        a = -a;
    }
    a = a % 1024;
    v = math_mul_fixed(v, a << 6);
    d = v - D_800DA524[D_800DA540->unkABA];
    if (d >= 0 ? max < d : max < -d) {
        if (d > 0) {
            v = D_800DA524[D_800DA540->unkABA] + max;
        } else {
            v = D_800DA524[D_800DA540->unkABA] - max;
        }
    }
    D_800DA524[D_800DA540->unkABA] = v;
    D_800DA53C = math_mul_fixed(v, 0x28B);
}
