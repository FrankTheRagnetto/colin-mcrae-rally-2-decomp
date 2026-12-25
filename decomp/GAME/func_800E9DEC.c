/* ai_turn_rival_car - Turns a rival car's nose directly towards where it steers, faster with speed but up to a limit, and adds a sideways push at the front wheels, three times stronger with the handbrake. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct {
    u8 p0[0x1B5]; u8 unk1B5; u8 p1[0x166]; V unk31C; V unk328; V unk334; u8 p2[0x84]; V unk3C4; u8 p3[0x10]; s32 unk3E0;
    u8 p4[0x220]; V unk604; V unk610; u8 p5[0xD4]; s32 unk6F0; u8 p6[0x38]; s32 unk72C; u8 p7[0xA0]; s32 unk7D0;
    u8 p8[0x2DC]; s16 unkAB0; u8 p9[0x16]; u8 unkAC8; u8 pA[0x2D]; u8 unkAF6;
} C;
extern s16 D_80013140[];
extern s32 D_800D6EC0;
extern C *D_800DB1CC;
#define c D_800DB1CC
#define ABS(x) ((x) < 0 ? -(x) : (x))
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_vector_length(V *);
void math_cross_product(V *, V *, V *);

void ai_turn_rival_car(void) {
    V a, b, d;
    s32 k, max, n, v, m;

    if (c->unkAC8 != 0 && c->unkAF6 != 0) {
        k = math_mul_fixed(0x624, D_800D6EC0);
        max = math_mul_fixed(0x312, D_800D6EC0);
        n = math_mul_fixed(c->unk3E0, 0x03E80000);
        c->unk3E0 = math_mul_fixed(n - math_mul_fixed(n, k), 0x41);
        if (ABS(c->unk72C) < 0x28F) {
            a.x = 0;
            a.y = 0;
            a.z = 0;
        } else {
            a.x = D_80013140[(c->unkAB0 + 0x400) & 0xFFF] * 4;
            a.y = 0;
            a.z = -(D_80013140[c->unkAB0 & 0xFFF] * 4);
        }
        math_rotate_vector(&b, &a, c->unk6F0);
        if (math_dot_product(&c->unk3C4, &c->unk31C) >= 0) {
            math_scale_vector(&b, &b, math_mul_fixed(c->unk72C, 0x2604));
        } else {
            math_scale_vector(&b, &b, -math_mul_fixed(c->unk72C, 0x2604));
        }
        a.x = c->unk31C.x + b.x;
        a.y = c->unk31C.y + b.y;
        a.z = c->unk31C.z + b.z;
        math_divide_vector(&a, &a, math_vector_length(&a));
        d.x = a.x - c->unk31C.x;
        d.y = a.y - c->unk31C.y;
        d.z = a.z - c->unk31C.z;
        m = math_vector_length(&d);
        if (m < max) {
            c->unk31C = a;
        } else {
            math_divide_vector(&a, &d, m);
            math_scale_vector(&a, &a, max);
            a.x = c->unk31C.x + a.x;
            a.y = c->unk31C.y + a.y;
            a.z = c->unk31C.z + a.z;
            math_divide_vector(&c->unk31C, &a, math_vector_length(&a));
        }
        math_scale_vector(&a, &c->unk31C, math_dot_product(&c->unk31C, &c->unk334));
        a.x = c->unk334.x - a.x;
        a.y = c->unk334.y - a.y;
        a.z = c->unk334.z - a.z;
        math_divide_vector(&c->unk334, &a, math_vector_length(&a));
        math_cross_product(&a, &c->unk334, &c->unk31C);
        math_divide_vector(&c->unk328, &a, math_vector_length(&a));
        math_scale_vector(&a, &c->unk328, math_dot_product(&c->unk3C4, &c->unk328));
        a.x = c->unk3C4.x - a.x;
        a.y = c->unk3C4.y - a.y;
        a.z = c->unk3C4.z - a.z;
        if (math_vector_length(&a) > 0) {
            v = math_mul_fixed(math_mul_fixed(0x1E0000, c->unk72C), c->unk7D0);
            if (c->unk1B5 != 0) {
                v += math_mul_fixed(v, 0x20000);
            }
            math_scale_vector(&a, &c->unk334, v);
            c->unk604.x += a.x;
            c->unk604.y += a.y;
            c->unk604.z += a.z;
            c->unk610.x += a.x;
            c->unk610.y += a.y;
            c->unk610.z += a.z;
        }
    }
}
