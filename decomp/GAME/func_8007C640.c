/* cam_update_follow_pose - Copies the car's position and direction for the camera to follow; while a special sway is on, it swings gently left and right around the car instead. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 m[3][3]; s32 t[3]; } M;
typedef struct { u8 p[0x6F0]; M *body, *view; } Car;
extern s16 D_80013140[];
extern V3 D_8005B2A0;
extern s16 D_800DAA44[];
extern s32 D_800DAC4C[];
extern M D_800DAC54[];
extern s32 D_800DACC4[];
extern Car *D_800DE5D0[];
void math_get_matrix(M *, M *);
void math_get_matrix_z_axis(V3 *, M *);
void math_set_matrix_x_axis(V3 *, M *);
void math_set_matrix_z_axis(V3 *, M *);
void math_set_matrix_y_axis(V3 *, M *);
s32 cam_get_custom_follow_time(s32);
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void math_combine_transforms(M *, M *, M *);
void math_cross_product(V3 *, V3 *, V3 *);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_vector_length(V3 *);
void math_blend_transforms(M *, M *, M *, s32, s32, s32, s32);
static inline s32 isin(s16 a) { return D_80013140[a & 0xFFF] * 4; }
static inline s32 icos(s16 a) { return D_80013140[(a + 0x400) & 0xFFF] * 4; }
static inline void level(M *m) {
    V3 x, z, y;
    y = D_8005B2A0;
    math_get_matrix_z_axis(&z, m);
    math_cross_product(&x, &y, &z);
    math_divide_vector(&x, &x, math_vector_length(&x));
    math_cross_product(&z, &x, &y);
    math_set_matrix_x_axis(&x, m);
    math_set_matrix_y_axis(&y, m);
    math_set_matrix_z_axis(&z, m);
}
void cam_update_follow_pose(u8 arg0) {
    M view, m, rot;
    s16 ang;
    s32 d, e;
    math_get_matrix(&D_800DAC54[arg0], D_800DE5D0[arg0]->body);
    if (D_800DAC4C[arg0] != 0) {
        d = math_div_fixed(cam_get_custom_follow_time(arg0) - 0x80000, 0x100000);
        ang = math_mul_fixed(D_80013140[D_800DAA44[arg0] & 0xFFF] * 4, d * 90 + 0x140000) / 360 >> 4;
        math_get_matrix(&view, D_800DE5D0[arg0]->view);
        m = D_800DAC54[arg0];
        level(&m);
        rot.m[0][0] = icos(ang);
        rot.m[1][0] = 0;
        rot.m[2][0] = -isin(ang);
        rot.m[0][1] = 0;
        rot.m[1][1] = 0x10000;
        rot.m[2][1] = 0;
        rot.m[0][2] = isin(ang);
        rot.m[1][2] = 0;
        rot.m[2][2] = icos(ang);
        rot.t[0] = 0;
        rot.t[1] = 0;
        rot.t[2] = 0;
        math_combine_transforms(&m, &rot, &m);
        math_blend_transforms(&D_800DAC54[arg0], &view, &m, D_800DACC4[arg0], D_800DACC4[arg0], D_800DACC4[arg0], 0);
    }
}
