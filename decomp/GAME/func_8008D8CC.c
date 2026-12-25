/* car_place_on_ground - Sets a car down at its starting place: finds the ground under it, tilts it to match the slope, drops it to the right height and makes its past position equal to the present one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r[3]; } Mat;
typedef struct { s32 m[3][3]; Vec t; } Frame;
typedef struct {
    u8 p0[0x244];
    Vec a244[8];
    Vec v2A4;
    Vec v2B0;
    Vec a2BC[4];
    Vec a2EC[4];
    Mat m31C;
    Mat m340;
    u8 p364[0x3AC - 0x364];
    Vec v3AC;
    u8 p3B8[0x448 - 0x3B8];
    Vec v448;
    Vec v454;
    Vec a460[8];
    Vec a4C0[8];
    u8 p520[0x6DC - 0x520];
    void *f6DC;
    u8 p6E0[0x10];
    Frame *f6F0;
    u8 p6F4[0x890 - 0x6F4];
    s32 f890;
    u8 p894[0xAC8 - 0x894];
    s8 fAC8;
    u8 pAC9[0xAF1 - 0xAC9];
    s8 fAF1;
    u8 pAF2[4];
    s8 fAF6;
    u8 pAF7[0xB04 - 0xAF7];
    s8 fB04[4];
} Car;
extern Car *D_800DB1CC;
void gfx_set_node_position(void *, void *);
void car_snap_surface_smoothing(void *);
void car_sample_ground(Car *, s32);
void car_find_ground_slope(void);
s32 math_dot_product(Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_vector_length(Vec *);
void math_divide_vector(Vec *, Vec *, s32);
void math_cross_product(Vec *, Vec *, Vec *);
void car_update_body_corners(Car *);
void car_find_touching_corners(void);
s32 trk_get_wetness_at_car(void *);
void car_update_surface_grip(Car *, s32);

void car_place_on_ground(Car *arg0) {
    Vec v;
    s32 i;

    D_800DB1CC = arg0;
    car_sample_ground(arg0, 8);
    car_find_ground_slope();
    D_800DB1CC->m31C.r[1] = D_800DB1CC->v448;
    math_scale_vector(&v, &D_800DB1CC->v448, math_dot_product(&D_800DB1CC->m31C.r[0], &D_800DB1CC->v448));
    v.x = D_800DB1CC->m31C.r[0].x - v.x;
    v.y = D_800DB1CC->m31C.r[0].y - v.y;
    v.z = D_800DB1CC->m31C.r[0].z - v.z;
    math_divide_vector(&D_800DB1CC->m31C.r[0], &v, math_vector_length(&v));
    math_cross_product(&v, &D_800DB1CC->m31C.r[0], &D_800DB1CC->m31C.r[1]);
    math_divide_vector(&D_800DB1CC->m31C.r[2], &v, math_vector_length(&v));
    D_800DB1CC->f6F0->m[0][0] = D_800DB1CC->m31C.r[0].x;
    D_800DB1CC->f6F0->m[1][0] = D_800DB1CC->m31C.r[0].y;
    D_800DB1CC->f6F0->m[2][0] = D_800DB1CC->m31C.r[0].z;
    D_800DB1CC->f6F0->m[0][1] = D_800DB1CC->m31C.r[1].x;
    D_800DB1CC->f6F0->m[1][1] = D_800DB1CC->m31C.r[1].y;
    D_800DB1CC->f6F0->m[2][1] = D_800DB1CC->m31C.r[1].z;
    D_800DB1CC->f6F0->m[0][2] = D_800DB1CC->m31C.r[2].x;
    D_800DB1CC->f6F0->m[1][2] = D_800DB1CC->m31C.r[2].y;
    D_800DB1CC->f6F0->m[2][2] = D_800DB1CC->m31C.r[2].z;
    car_update_body_corners(D_800DB1CC);
    { s32 p, q; p = D_800DB1CC->f890; i = D_800DB1CC->a244[0].y; p = p - i; i = D_800DB1CC->v2A4.y + p; D_800DB1CC->v2A4.y = i; }
    D_800DB1CC->f6F0->t.x = D_800DB1CC->v2A4.x;
    D_800DB1CC->f6F0->t.y = D_800DB1CC->v2A4.y;
    D_800DB1CC->f6F0->t.z = D_800DB1CC->v2A4.z;
    gfx_set_node_position(D_800DB1CC->f6DC, &D_800DB1CC->v2A4);
    car_update_body_corners(D_800DB1CC);
    car_find_touching_corners();
    D_800DB1CC->v3AC = D_800DB1CC->m31C.r[0];
    car_update_surface_grip(D_800DB1CC, trk_get_wetness_at_car(D_800DB1CC));
    car_snap_surface_smoothing(D_800DB1CC);
    for (i = 0; i < 4; i++) {
        D_800DB1CC->a2EC[i] = D_800DB1CC->a2BC[i] = D_800DB1CC->a244[i];
    }
    for (i = 0; i < 8; i++) {
        D_800DB1CC->a4C0[i] = D_800DB1CC->a460[i];
    }
    D_800DB1CC->v454 = D_800DB1CC->v448;
    D_800DB1CC->v2B0 = D_800DB1CC->v2A4;
    D_800DB1CC->m340 = D_800DB1CC->m31C;
    D_800DB1CC->fB04[0] = D_800DB1CC->fB04[1] = D_800DB1CC->fB04[2] = D_800DB1CC->fB04[3] = 1;
    D_800DB1CC->fAC8 = 4;
    D_800DB1CC->fAF6 = 1;
    D_800DB1CC->fAF1 = 1;
}
