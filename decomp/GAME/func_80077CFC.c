/* cam_update_chase_view - Every tick, swings a chase camera gently round behind the car, following more or less quickly depending on the ground, then places it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 m[3][3]; V3 t; } M;
typedef struct { u8 id, view, car; } Cam;
typedef struct { u8 p[0xA1C]; s32 fA1C; } Car;
extern s16 D_80013140[];
extern s32 D_800D6EC0;
extern u8 D_800DA6B8[];
extern s32 D_800DA6C8[];
extern V3 D_800DA718[];
extern V3 D_800DA748[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void math_set_identity_transform(M *);
void math_cross_product(V3 *, V3 *, V3 *);
void math_get_matrix_y_axis(V3 *, M *);
void math_get_matrix_z_axis(V3 *, M *);
void math_set_matrix_x_axis(V3 *, M *);
void math_set_matrix_z_axis(V3 *, M *);
void math_set_matrix_y_axis(V3 *, M *);
void cam_place_chase_view(Cam *, M *);
void math_blend_transforms(M *, M *, M *, s32, s32, s32, s32);
void math_level_transform(M *);
Car *car_get(s32);
#define NEAR(a, b) ((a) - (b) >= 0 ? (a) - (b) < 0x51E : (b) - (a) < 0x51E)
#define S (D_80013140[0x200] * 4)
#define K (D_80013140[0x600] * 4)
void cam_update_chase_view(Cam *arg0, M *arg1, u8 arg2) {
    M cur, want;
    V3 side, old;
    u8 id = arg0->id;
    s32 step, k;
    math_cross_product(&side, &D_800DA718[id], &D_800DA748[id]);
    math_set_identity_transform(&want);
    math_set_matrix_x_axis(&side, &want);
    math_set_matrix_y_axis(&D_800DA718[id], &want);
    math_set_matrix_z_axis(&D_800DA748[id], &want);
    if (arg2) {
        cur = want;
    } else {
        cur = *arg1;
        cur.m[0][0] = -arg1->m[0][2];
        cur.m[1][0] = -arg1->m[1][2];
        cur.m[2][0] = -arg1->m[2][2];
        cur.m[0][2] = arg1->m[0][0];
        cur.m[1][2] = arg1->m[1][0];
        cur.m[2][2] = arg1->m[2][0];
    }
    if (arg2) math_level_transform(&cur);
    if (D_800DA6B8[id] == 3) {
        old.x = cur.m[0][1];
        old.y = cur.m[1][1];
        old.z = cur.m[2][1];
        cur.m[0][1] = math_mul_fixed(cur.m[0][2], K) + math_mul_fixed(cur.m[0][1], S);
        cur.m[1][1] = math_mul_fixed(cur.m[1][2], K) + math_mul_fixed(cur.m[1][1], S);
        cur.m[2][1] = math_mul_fixed(cur.m[2][2], K) + math_mul_fixed(cur.m[2][1], S);
        cur.m[0][2] = math_mul_fixed(cur.m[0][2], S) - math_mul_fixed(old.x, K);
        cur.m[1][2] = math_mul_fixed(cur.m[1][2], S) - math_mul_fixed(old.y, K);
        cur.m[2][2] = math_mul_fixed(cur.m[2][2], S) - math_mul_fixed(old.z, K);
    }
    if (!(NEAR(want.m[0][0], cur.m[0][0]) && NEAR(want.m[1][0], cur.m[1][0]) && NEAR(want.m[2][0], cur.m[2][0])
        && NEAR(want.m[0][1], cur.m[0][1]) && NEAR(want.m[1][1], cur.m[1][1]) && NEAR(want.m[2][1], cur.m[2][1])
        && NEAR(want.m[0][2], cur.m[0][2]) && NEAR(want.m[1][2], cur.m[1][2]) && NEAR(want.m[2][2], cur.m[2][2]))) {
        s32 *rate = &D_800D6EC0;
        s32 amount;
        if (D_800DA6B8[id] == 4) k = D_800DA6C8[arg0->view];
        else k = 0xE0000;
        step = math_div_fixed(*rate, k);
        amount = math_mul_fixed(step, car_get(arg0->car)->fA1C);
        math_blend_transforms(&cur, &want, &cur, amount, amount, 0x10000, 0);
        math_get_matrix_y_axis(&D_800DA718[id], &cur);
        math_get_matrix_z_axis(&D_800DA748[id], &cur);
    }
    cam_place_chase_view(arg0, arg1);
}
