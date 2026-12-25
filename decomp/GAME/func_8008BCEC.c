/* car_compute_forces - First half of every car's step: remembers where it was, reads pedals, gears and steering, then works out weight, springs, grip, engine pull and brakes, and the new engine speed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r[3]; } Mat;
typedef struct { s32 m[3][3]; Vec t; } Frame;
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
typedef struct {
    u8 p0[0x244];
    Vec v244[4];
    u8 p274[0x30];
    Vec v2A4;
    Vec v2B0;
    Vec v2BC[4];
    Vec v2EC[4];
    Mat m31C;
    Mat m340;
    u8 p364[0xE4];
    Vec v448;
    u8 p454[0x12C];
    Vec v580;
    Vec v58C;
    u8 p598[0xC];
    Vec v5A4[8];
    Vec v604[8];
    Vec v664;
    u8 p670[0x80];
    Frame *f6F0;
    u8 p6F4[0x1C];
    s32 f710;
    u8 p714[0x18];
    s32 f72C;
    u8 p730[0x14];
    s32 f744;
    u8 p748[0x10];
    s32 f758;
    s32 f75C;
    u8 p760[0x8];
    s32 f768;
    u8 p76C[0x68];
    s32 f7D4;
    u8 p7D8[0x10];
    s32 f7E8;
    u8 p7EC[0x8];
    s32 f7F4;
    u8 p7F8[0x1C];
    s32 f814;
    u8 p818[0x4];
    s32 f81C;
    u8 p820[0x4];
    s32 f824[4];
    s32 f834[4];
    u8 p844[0x258];
    s16 fA9C;
    s16 fA9E[3];
    u8 pAA4[0x16];
    s8 fABA;
    u8 pABB[0x4];
    s8 fABF;
    u8 pAC0[0x5];
    u8 fAC5;
    u8 fAC6;
    u8 fAC7;
    u8 pAC8[0x2E];
    s8 fAF6;
    u8 pAF7[0x19];
    u8 fB10;
    u8 fB11;
    u8 fB12;
    u8 pB13[0x5];
    u8 fB18;
    u8 pB19[0x6];
    u8 fB1F;
} Car;
typedef struct { u8 p[0x469]; u8 f469, f46A; } Drv;
extern s32 D_800D6EC0;
extern Car *D_800DB1CC;
extern Drv *D_800DB1D0;
extern Vec D_800DB1F8;
extern s32 D_800DB204;
extern s32 D_800DB208;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector_inverse(Vec *, Vec *, Frame *);
void sys_fill_memory(void *, s32, s32);
s16 trk_find_square_and_neighbours(Vec *, s16 *);
void car_balance_head_to_head_power(Car *, s16 *, s32);
void car_bounce_rev_limiter(void);
void car_aim_wheels(void);
void car_compute_grip_limits(void);
void car_update_corner_speeds(void);
void car_move_body(void);
void car_drive_wheels(void);
void car_update_engine_revs(void);
void car_scrape_body(void);
void car_count_wheels_on_ground(void);
void car_lean_body_on_suspension(void);
void car_apply_driver_controls(Car *, s32);
void car_flicker_damaged_headlights(Car *);
Drv *car_get_damage_record(s32);
void car_update_body_parts_visibility(Car *);
void car_update_surface_grip(Car *, s32);
s32 trk_get_wetness_at_car(Car *);
#define ABS(x) ((x) < 0 ? -(x) : (x))

static __inline__ void GripV(s32 t) {
    s32 v;
    if (t > 0xF0A2) { D_800DB204 = 0xE666; return; }
    v = math_mul_fixed(math_div_fixed(0x10000, 0x3D70), t - 0xB333);
    if (v < 0) v = 0;
    D_800DB204 = math_mul_fixed(0xE666, v);
}
static __inline__ Car *Get(Car *cars, s16 *idx, s32 i) { return &cars[idx[i]]; }
#define LOOP for (i = n, i--; i >= 0; i--)
#define SETCAR D_800DB1CC = &cars[idx[i]];
void car_compute_forces(Car *cars, s16 *idx, s16 n) {
    s32 i;
    s32 j;
    s32 k;

    car_balance_head_to_head_power(cars, idx, n);
    LOOP {
        Car *c;
k = idx[i]; c = &cars[k]; SET(&D_800DB1F8, 0, 0, 0); D_800DB204 = 0; D_800DB1CC = c; c->f744 = math_mul_fixed(0xCCC, D_800D6EC0);
        c->f7E8 = math_mul_fixed(0xCCC, D_800D6EC0);
        c->f7F4 = math_mul_fixed(0x1999, D_800D6EC0);
        c->f7D4 = math_mul_fixed(0x3333, D_800D6EC0);
        for (j = 0; j < 4; j++) {
            D_800DB1CC->v2EC[j] = D_800DB1CC->v2BC[j];
            D_800DB1CC->v2BC[j] = D_800DB1CC->v244[j];
        }
        D_800DB1CC->v2B0 = D_800DB1CC->v2A4;
        D_800DB1CC->m340 = D_800DB1CC->m31C;
        if (D_800DB1CC->fB18 == 0) {
            if (D_800DB1CC->fB10) {
                D_800DB1CC->fB18 = 1;
                D_800DB1CC->fAC5 = 200;
            } else if (D_800DB1CC->fB11) {
                D_800DB1CC->fB18 = 1;
                D_800DB1CC->fAC6 = 200;
            } else if (D_800DB1CC->fB12) {
                D_800DB1CC->fB18 = 1;
                D_800DB1CC->fAC7 = 200;
            }
        }
        car_update_surface_grip(D_800DB1CC, trk_get_wetness_at_car(D_800DB1CC));
        if (D_800DB1CC->fABF) {
            s32 d;
            if (D_800DB1CC->f768 == 0) {
                d = D_800DB1CC->f72C * 4 - D_800DB1CC->f81C;
            } else {
                d = D_800DB1CC->f72C * 4 - D_800DB1CC->f814;
            }
            if (d > -0x1999) {
                D_800DB1CC->fABF = 0;
            } else {
                D_800DB1CC->fABF--;
            }
        }
        car_flicker_damaged_headlights(D_800DB1CC);
        car_update_body_parts_visibility(D_800DB1CC);
    }
    LOOP {
        k = idx[i];
        D_800DB1CC = &cars[k];
        car_apply_driver_controls(D_800DB1CC, i);
        {
        for (j = 3; j >= 0; j--) {
            D_800DB1CC->f824[j] = 0;
            D_800DB1CC->f834[j] = 0;
        } }
    }
    LOOP {
        SETCAR
        { Vec v;
        D_800DB1CC->fAF6 = 1;
        math_rotate_vector_inverse(&v, &D_800DB1CC->v448, D_800DB1CC->f6F0);
        if (v.y < 0x107 || math_mul_fixed(ABS(v.y), 0x93CD) < ABS(v.x) || math_mul_fixed(ABS(v.y), 0x10000) < ABS(v.z)) {
            D_800DB1CC->fAF6 = 0;
        } }
    }
    LOOP {
        k = idx[i];
        D_800DB1CC = &cars[k];
        D_800DB1D0 = car_get_damage_record(D_800DB1CC->fABA);
        if (D_800DB1D0->f46A == 0 && D_800DB1D0->f469 != 0) {
            D_800DB1D0->f469--;
        }
        D_800DB1D0->f46A = 0;
        car_update_corner_speeds();
        sys_fill_memory(D_800DB1CC->v5A4, 0, 0x60);
        sys_fill_memory(D_800DB1CC->v604, 0, 0x60);
        D_800DB1CC->v664.x = 0;
        D_800DB1CC->v664.y = -math_mul_fixed(D_800DB1CC->f710, math_mul_fixed(0x8000, D_800DB208));
        D_800DB1CC->v664.z = 0;
        car_count_wheels_on_ground();
        car_lean_body_on_suspension();
        GripV(D_800DB1CC->v448.y);
        car_compute_grip_limits();
        car_aim_wheels();
    }
    LOOP {
        SETCAR
        D_800DB1D0 = car_get_damage_record(D_800DB1CC->fABA);
        car_drive_wheels();
    }
    LOOP {
        SETCAR
        car_scrape_body();
    }
    LOOP {
        SETCAR
        D_800DB1D0 = car_get_damage_record(D_800DB1CC->fABA);
        car_move_body();
    }
    LOOP {
        SETCAR
        D_800DB1CC->f75C = D_800DB1CC->f758;
        car_update_engine_revs();
        car_bounce_rev_limiter();
        SET(&D_800DB1CC->v580, 0, 0, 0);
        SET(&D_800DB1CC->v58C, 0, 0, 0);
    }
    LOOP {
        k = idx[i];
        D_800DB1CC = &cars[k];
        D_800DB1CC->fA9C = trk_find_square_and_neighbours(&D_800DB1CC->v2A4, D_800DB1CC->fA9E);
    }
}
