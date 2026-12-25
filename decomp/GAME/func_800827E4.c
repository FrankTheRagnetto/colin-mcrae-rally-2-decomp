/* car_compute_grip_limits - Works out how hard the ground pushes on each wheel or body corner, and from that how much grip each can give before and after it starts sliding, depending on surface and tyre. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[9]; } Rot;
typedef struct {
    u8 pad0[0x60];
    Rot rot[8];        /* 0x60 */
    Vec v180[8];       /* 0x180 */
    u8 pad1E0[0x268];
    Vec v448;
    u8 pad454[0xC];
    Vec v460[8];
    u8 pad4C0[0xE4];
    Vec v5A4[8];
    u8 pad604[0x60];
    Vec v664;
    u8 pad670[0xA0];
    s32 unk710;
    u8 pad714[0x18];
    s32 unk72C;
    u8 pad730[0x134];
    s32 unk864;
    s32 unk868;
    s32 unk86C[4];
    u8 pad87C[0x138];
    s32 unk9B4[8];
    s32 unk9D4[8];
    s32 unk9F4[4];
    s32 unkA04[4];
    u8 padA14[0xB4];
    u8 unkAC8;
    u8 padAC9[3];
    s8 unkACC[8];
    s8 unkAD4;
    u8 padAD5[0x21];
    u8 unkAF6;
    u8 padAF7[0xD];
    u8 unkB04[4];
} Car;
extern Car *D_800DB1CC;
extern Vec D_800DB1D8;
extern Vec D_800DB1F8;
extern s32 D_800DB204;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 math_dot_product(Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
void math_divide_vector(Vec *, Vec *, s32);
#define ADD(a, b) (a)->x += (b)->x; (a)->y += (b)->y; (a)->z += (b)->z
#define SUB(d, a, b) (d)->x = (a)->x - (b)->x; (d)->y = (a)->y - (b)->y; (d)->z = (a)->z - (b)->z

void car_compute_grip_limits(void) {
    Vec a;
    Vec dir;
    s32 slope = 0;
    s32 i;
    s32 f;
    s32 k;
    s32 n;

    n = D_800DB1CC->unkAD4;
    if (n == 0) {
        D_800DB1CC->unk864 = 0;
    } else if (n == 4) {
        D_800DB1CC->unk864 = D_800DB1CC->unk710 / 4;
    } else if (n == 2) {
        D_800DB1CC->unk864 = D_800DB1CC->unk710 / 2;
    } else if (n == 1) {
        D_800DB1CC->unk864 = D_800DB1CC->unk710;
    } else {
        D_800DB1CC->unk864 = D_800DB1CC->unk710 / n;
    }
    dir = D_800DB1CC->v448;
    f = math_dot_product(&dir, &D_800DB1D8);
    f = -math_mul_fixed(D_800DB1CC->unk864 + 0x1E0000, f);
    math_scale_vector(&a, &dir, math_mul_fixed(f, 0x10000));
    k = math_mul_fixed(D_800DB1CC->unk72C, math_mul_fixed(0x1CCCC, 0x10000));
    if (k > 0x1CCCC) {
        k = 0x1CCCC;
    }
    k += 0x10000;
    for (i = 0; i < 8; i++) {
        if (D_800DB1CC->unkACC[i] != 0) {
            if (i < 4) {
                if (D_800DB1CC->unkB04[i] == 0) {
                    D_800DB1CC->unk9D4[i] = 0;
                    D_800DB1CC->unk9B4[i] = 0;
                    D_800DB1CC->unk9F4[i] = 0;
                    D_800DB1CC->unkA04[i] = 0;
                    continue;
                }
            } else {
                D_800DB1CC->unk9D4[i] = 0;
                D_800DB1CC->unk9B4[i] = 0;
                continue;
            }
        }
        if (n != 4) {
            ADD(&D_800DB1CC->v5A4[i], &a);
        }
        if (i < 4 && D_800DB1CC->unkAF6 != 0) {
            f = math_mul_fixed(D_800DB1CC->unk86C[i] + 0x1E0000, math_mul_fixed(D_800DB1CC->v460[i].y, 0x8000));
            D_800DB1CC->unkA04[i] = math_mul_fixed(f, D_800DB1CC->rot[i].m[2] + D_800DB1CC->v180[i].y);
            D_800DB1CC->unk9F4[i] = math_mul_fixed(f, D_800DB1CC->rot[i].m[0] + D_800DB1CC->v180[i].y);
        } else {
            D_800DB1CC->unk9B4[i] = math_mul_fixed(f, D_800DB1CC->rot[i].m[2]);
            D_800DB1CC->unk9D4[i] = math_mul_fixed(f, D_800DB1CC->rot[i].m[0]);
            D_800DB1CC->unk9B4[i] = math_mul_fixed(D_800DB1CC->unk9B4[i], k);
            D_800DB1CC->unk9D4[i] = math_mul_fixed(D_800DB1CC->unk9D4[i], k);
        }
    }
    if (D_800DB1CC->unkAD4 > 0 || D_800DB1CC->unkAC8 != 0) {
        math_scale_vector(&a, &dir, math_dot_product(&D_800DB1CC->v664, &dir));
        SUB(&a, &D_800DB1CC->v664, &a);
        math_scale_vector(&a, &a, 0x10000 - D_800DB204);
        if (D_800DB1CC->unkAF6 == 0) {
            if (D_800DB1CC->unkAD4 > 0) {
                math_divide_vector(&D_800DB1F8, &a, D_800DB1CC->unkAD4 << 16);
            } else {
                math_divide_vector(&D_800DB1F8, &a, D_800DB1CC->unkAC8 << 16);
            }
        if (slope <= 0xF0A2) {
            s32 t = math_mul_fixed(math_div_fixed(0x10000, 0x3D70), -0xB333);
            if (t < 0) {
                t = 0;
            }
            math_scale_vector(&D_800DB1F8, &D_800DB1F8, t);
        }
        } else {
            if (D_800DB1CC->unkAC8 != 0) {
                math_divide_vector(&D_800DB1F8, &a, D_800DB1CC->unkAC8 << 16);
            } else {
                math_divide_vector(&D_800DB1F8, &a, D_800DB1CC->unkAD4 << 16);
            }
                if (slope <= 0xF0A2) {
            s32 t = math_mul_fixed(math_div_fixed(0x10000, 0x3D70), -0xB333);
            if (t < 0) {
                t = 0;
            }
            math_scale_vector(&D_800DB1F8, &D_800DB1F8, t);
        }
        }
    }
    if (D_800DB1CC->unkAD4 > 0) {
        D_800DB1CC->v664 = a;
    }
}
