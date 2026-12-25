/* ai_run_rival_physics - Moves the rival cars with a lighter version of the driving physics: grip, gears, engine, steering, tyre forces and body lean, one stage at a time for all of them. A rival that has been hit gets the full physics instead. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 w[9]; } M3; //=24
typedef struct {
    u8 p0[0x2A4];
    V3 pos;
    V3 old;
    u8 p1[0x60];
    M3 m;
    M3 mOld;
    u8 p2[0x21C];
    V3 f580;
    V3 f58C;
    u8 p3[0xC];
    V3 f5A4[8];
    V3 f604[8];
    u8 p4[0xAC];
    s32 f710;
    u8 p5[0x18];
    s32 speed;
    u8 p6[0x14];
    s32 f744;
    u8 p7[0x10];
    s32 f758;
    u8 p8[0x4];
    s32 f760;
    u8 p9[0x4];
    s32 f768;
    u8 pA[0x68];
    s32 f7D4;
    u8 pB[0x10];
    s32 f7E8;
    u8 pC[0x8];
    s32 f7F4;
    u8 pD[0x1C];
    s32 f814;
    u8 pE[0x4];
    s32 f81C;
    u8 pF[0x4];
    s32 f824[4];
    s32 f834[4];
    u8 p10[0x24];
    s32 f868;
    s32 f86C[4];
    u8 p11[0x220];
    s16 fA9C;
    s16 fA9E;
    u8 p12[0x1A];
    s8 id;
    u8 p13[0x4];
    s8 wait;
    u8 p14[0x8];
    u8 nOn;
    u8 p15[0x2D];
    u8 on;
    u8 p16[0xD];
    u8 wOn[4];
    u8 p17[0x18];
} Car;
extern s32 D_800D6EC0;
extern Car *D_800DB1CC;
extern void *D_800DB1D0;
extern Car *D_800DB1E4;
extern s16 *D_800DB1E8;
extern s16 D_800DB1EC;
extern V3 D_800DB1F8;
extern s32 D_800DB204;
s32 math_mul_fixed(s32, s32);
s32 trk_find_square_and_neighbours(V3 *, s16 *);
void car_aim_wheels(void);
void car_apply_driver_controls(Car *, s32);
void *car_get_damage_record(s32);
void ai_set_rival_tyre_limits(void);
void ai_turn_rival_car(void);
void ai_move_rival_car(void);
void ai_apply_rival_tyre_forces(void);
void ai_update_rival_wheel_slip(void);
void ai_compute_rival_drive_force(void);
void ai_update_rival_engine_revs(void);
void ai_lean_rival_body(void);
void ai_compute_axle_velocities(void);
void ai_set_tyre_grip(Car *, s32);

#define Z(p) p.x = 0; p.y = 0; p.z = 0;
#define ZN(p) { V3 *r = p; r->x = 0; r->y = 0; r->z = 0; }
#define SEL k = list[i]; D_800DB1CC = &cars[k];
void ai_run_rival_physics(Car *cars, s16 *list, s16 n) {
    s32 i, j, d, k;
    Car *c;

    i = n; i--;
    D_800DB1E4 = cars;
    D_800DB1E8 = list;
    D_800DB1EC = n;
    for (; i >= 0; i--) {
        k = list[i]; Z(D_800DB1F8) D_800DB204 = 0;
        c = D_800DB1CC = &cars[k];
        c->f744 = math_mul_fixed(0xCCC, D_800D6EC0);
        c->f7E8 = math_mul_fixed(0xCCC, D_800D6EC0);
        c->f7F4 = math_mul_fixed(0x1999, D_800D6EC0);
        c->f7D4 = math_mul_fixed(0x3333, D_800D6EC0);
        D_800DB1CC->old = D_800DB1CC->pos;
        D_800DB1CC->mOld = D_800DB1CC->m;
        ai_set_tyre_grip(D_800DB1CC, 0);
        if (D_800DB1CC->wait) {
            if (D_800DB1CC->f768 == 0) d = D_800DB1CC->speed * 4 - D_800DB1CC->f81C;
            else d = D_800DB1CC->speed * 4 - D_800DB1CC->f814;
            if (d >= -0x1998) D_800DB1CC->wait = 0;
            else D_800DB1CC->wait--;
        }
    }
    i = n; i--;
    for (; i >= 0; i--) {
        SEL
        car_apply_driver_controls(D_800DB1CC, i);
        for (j = 3; j >= 0; j--) {
            D_800DB1CC->f824[j] = 0;
            D_800DB1CC->f834[j] = 0;
        }
    }
    i = n; i--;
    for (; i >= 0; i--) {
        SEL
        D_800DB1D0 = car_get_damage_record(D_800DB1CC->id);
        ai_compute_axle_velocities();
        for (j = 7; j >= 0; j--) {
            c = (Car *)(j * 12 + (u32)D_800DB1CC); ZN(&c->f5A4[0]) ZN(&c->f604[0])
        }
        if (D_800DB1CC->on) {
            for (j = 0; j < 4; j++) {
                D_800DB1CC->wOn[j] = 1;
                D_800DB1CC->nOn++;
            }
            D_800DB1CC->nOn = 4;
            D_800DB1CC->f868 = D_800DB1CC->f710 / 4;
            for (j = 3; j >= 0; j--) D_800DB1CC->f86C[j] = D_800DB1CC->f868;
        }
    }
    i = n; i--;
    for (; i >= 0; i--) {
        SEL
        D_800DB1D0 = car_get_damage_record(D_800DB1CC->id);
        ai_lean_rival_body();
        if (D_800DB1CC->on) {
            ai_set_rival_tyre_limits();
            car_aim_wheels();
        }
    }
    i = n; i--;
    for (; i >= 0; i--) {
        SEL
        D_800DB1D0 = car_get_damage_record(D_800DB1CC->id);
        if (D_800DB1CC->on) {
            ai_compute_rival_drive_force();
            ai_apply_rival_tyre_forces();
            ai_update_rival_wheel_slip();
        }
    }
    i = n; i--;
    for (; i >= 0; i--) {
        SEL
        D_800DB1D0 = car_get_damage_record(D_800DB1CC->id);
        if (D_800DB1CC->on) ai_turn_rival_car();
    }
    i = n; i--;
    for (; i >= 0; i--) {
        SEL
        D_800DB1D0 = car_get_damage_record(D_800DB1CC->id);
        ai_move_rival_car();
    }
    i = n; i--;
    for (; i >= 0; i--) {
        SEL
        if (D_800DB1CC->on) {
            ai_update_rival_engine_revs();
            D_800DB1CC->f760 = D_800DB1CC->f758;
        }
        Z(D_800DB1CC->f580)
        Z(D_800DB1CC->f58C)
    }
    i = n; i--;
    for (; i >= 0; i--) {
        SEL
        D_800DB1CC->fA9C = trk_find_square_and_neighbours(&D_800DB1CC->pos, &D_800DB1CC->fA9E);
    }
}
