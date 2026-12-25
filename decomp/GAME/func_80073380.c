/* car_bend_aerial - Makes one aerial sway like a spring from the car's movement and the wind. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 pad[0xABA]; s8 unkABA; } C;
typedef struct { V a; s32 b[3]; s32 unk18, unk1C; u8 unk20; } T;
typedef struct { V a; V b; s32 c[2]; } U;
extern s32 D_800D6EC0;
extern T **D_800DA474;
extern V D_800DA484;
extern U *D_800DA4E4[];
extern C *D_800DA540;
s32 math_mul_fixed(s32, s32);
s32 math_dot_product(V *, V *);
void math_scale_vector(V *, V *, s32);

void car_bend_aerial(u8 arg0) {
    V a, b;
    T *t = &D_800DA474[D_800DA540->unkABA][arg0];
    V *q = &D_800DA4E4[D_800DA540->unkABA][arg0].b;

    if (t->unk20 == 0) {
        a = D_800DA484;
        math_scale_vector(&b, q, math_dot_product(&a, q));
        a.x -= b.x;
        a.y -= b.y;
        a.z -= b.z;
        t->unk18 -= a.x;
        t->unk1C -= a.z;
        t->unk18 += math_mul_fixed(D_800D6EC0, -math_mul_fixed(0x20000, t->a.x) - math_mul_fixed(0x3333, t->unk18));
        t->unk1C += math_mul_fixed(D_800D6EC0, -math_mul_fixed(0x20000, t->a.z) - math_mul_fixed(0x3333, t->unk1C));
        t->a.x += math_mul_fixed(D_800D6EC0, t->unk18);
        t->a.z += math_mul_fixed(D_800D6EC0, t->unk1C);
        t->a.y = 0x10000;
    }
}
