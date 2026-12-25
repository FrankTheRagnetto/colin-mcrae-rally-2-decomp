/* cam_place_in_cockpit - Places the inside camera on the driver's head, so it moves with the head as the car brakes and corners. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[3][3]; s32 t[3]; } M;
typedef struct { u8 a, b, c; u8 p[5]; M m; s32 f38, f3C, f40, f44, f48, f4C; } P;
typedef struct { u8 p[0x48]; M m; } C;
typedef struct { u8 p[0x6F4]; M *f6F4; } O;
extern s16 D_800D6E2C;
extern V D_800D6E30;
extern C *D_800DA95C[];
extern O *D_800DE5D0[];
void math_set_identity_transform(M *);
void math_combine_transforms(M *, M *, M *);
void func_8002E2A8(V *, M *);
void math_pitch_transform(M *, s32);

void cam_place_in_cockpit(P *arg0) {
    V v;
    M a, b, c;

    v = D_800D6E30;
    math_set_identity_transform(&c);
    func_8002E2A8(&v, &c);
    math_set_identity_transform(&a);
    a.m[0][0] = 0;
    a.m[1][0] = 0;
    a.m[2][0] = -0x10000;
    a.m[0][1] = 0;
    a.m[1][1] = 0x10000;
    a.m[2][1] = 0;
    a.m[0][2] = 0x10000;
    a.m[1][2] = 0;
    a.m[2][2] = 0;
    math_pitch_transform(&a, D_800D6E2C);
    func_8002E2A8(&D_800D6E30, &a);
    math_combine_transforms(&b, &a, &D_800DA95C[arg0->c]->m);
    math_combine_transforms(&arg0->m, &b, D_800DE5D0[arg0->c]->f6F4);
    arg0->f44 = 0xB333;
    arg0->f38 = 0x10000;
    arg0->f3C = 0x1999;
    arg0->f48 = 0;
    arg0->f4C = 0x10000;
    arg0->f40 = 0;
}
