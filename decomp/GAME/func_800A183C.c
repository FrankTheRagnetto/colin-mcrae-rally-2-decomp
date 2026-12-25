/* car_place_body_and_wheels - After the physics, puts each car's body in its place in the scene and works out where every wheel sits, how far it is steered, spun and bent. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[9]; Vec t; } Mtx;
typedef struct { u8 pad0[0x48]; Mtx m; u8 pad78[0x3D]; u8 unkB5; } Part;
typedef struct { u8 pad0[0x240]; s32 w[34]; } Ai;
typedef struct { s32 a, b; } Pair;
typedef struct {
    Mtx m0;            /* 0x0 */
    Mtx m1;            /* 0x30 */
    u8 pad60[0x31C];
    Vec wheel[4];      /* 0x37C */
    u8 pad3AC[0x30C];
    Pair off[4];       /* 0x6B8 */
    Part *part0;       /* 0x6D8 */
    Part *part1;
    Part *part2;
    u8 pad6E4[0x1F8];
    s32 unk8DC[4];
    s32 unk8EC[4];
    u8 pad8FC[0x10];
    s32 unk90C;
    u8 pad910[0x10];
    s32 unk920[4];
    u8 pad930[0x104];
    s32 unkA34;
    u8 padA38[0x7C];
    s16 unkAB4;
    u8 padAB6[4];
    s8 unkABA;
    s8 unkABB;
    u8 padABC[0x39];
    u8 unkAF5;
    u8 padAF6[0x28];
    u8 unkB1E;
    u8 unkB1F;
} Car;
typedef struct { Vec v[2]; } Pose;
extern Car *D_800D7064;
extern s32 D_800D706C[];
extern s32 D_800D70A0[];
extern s16 D_800DE580[][4];
extern Pose D_800DE5E8[][4];
u8 race_is_head_to_head_stage(void);
u8 race_has_rival_cars(void);
u8 *car_get_model_info(s32);
void math_get_matrix_y_axis(Vec *, Mtx *);
void math_get_matrix_position(Vec *, Mtx *);
void func_8002E2A8(Vec *, Mtx *);
void math_set_matrix(Mtx *, Mtx *);
void math_scale_vector(Vec *, Vec *, s32);
u8 race_is_cheat_on(s32);
s32 math_mul_fixed(s32, s32);
Ai *car_get_damage_record(s32);

void car_place_body_and_wheels(s16 *list, s16 n) {
    Vec a;
    Vec b;
    Vec c;
    s32 k;
    s32 i;
    s32 id;
    Car *car;
    u8 kind;
    Ai *ai;
    s16 ang;
    s16 h;
    s32 t;

    k = n;
    while (--k >= 0) {
        id = list[k];
        car = &D_800D7064[id];
        if (car->unkB1E == 0) {
            kind = car->unkABB;
            if ((race_is_head_to_head_stage() || race_has_rival_cars()) && car->unkABA > 0) {
                kind = *car_get_model_info(car->unkABA);
            }
            if (car->unk90C != 0) {
                car->m0.t.y += car->unk90C;
                car->m1.t.y += car->unk90C;
            }
            math_get_matrix_y_axis(&a, &car->m0);
            if (kind != car->unkABB) {
                math_scale_vector(&a, &a, D_800D706C[car->unkABB] + D_800D70A0[kind]);
            } else {
                math_scale_vector(&a, &a, D_800D706C[kind]);
            }
            if (race_is_cheat_on(6)) {
                math_get_matrix_y_axis(&b, &car->part0->m);
                math_scale_vector(&b, &b, math_mul_fixed(car->unkA34, 0x8000));
                a.x += b.x;
                a.y += b.y;
                a.z += b.z;
            }
            math_get_matrix_position(&c, &car->m0);
            c.x += a.x;
            c.y += a.y;
            c.z += a.z;
            func_8002E2A8(&c, &car->m0);
            math_get_matrix_position(&c, &car->m1);
            c.x += a.x;
            c.y += a.y;
            c.z += a.z;
            func_8002E2A8(&c, &car->m1);
            math_set_matrix(&car->m0, &car->part0->m);
            math_set_matrix(&car->m1, &car->part1->m);
        }
    }
    k = n;
    while (--k >= 0) {
        id = list[k];
        car = &D_800D7064[id];
        if (car->unkB1E == 0 && car->part2->unkB5 != 0) {
            Pose *pose = D_800DE5E8[id];

            h = car->unkAB4;
            if (car->unkAF5 != 0) {
                for (i = 3; i >= 0; i--) {
                    pose[i].v[0] = car->wheel[i];
                }
            } else {
                ai = car_get_damage_record(id);
                for (i = 3; i >= 0; i--) {
                    ang = (math_mul_fixed(0x50000, ai->w[i]) / 360) >> 4;
                    if (i < 2) {
                        (pose[i].v + 1)->x = ang * 5760;
                        (pose[i].v + 1)->y = h * 5760;
                        (pose[i].v + 1)->z = D_800DE580[id][i] * 5760;
                    } else {
                        (pose[i].v + 1)->x = ang * 5760;
                        (pose[i].v + 1)->y = 0;
                        (pose[i].v + 1)->z = D_800DE580[id][i] * 5760;
                    }
                    a = car->wheel[i];
                    a.y += car->unk8DC[i];
                    t = car_get_damage_record(car->unkABA)->w[i + 4] + car->unk920[i];
                    if (t > 0x10000) {
                        t = 0x10000;
                    }
                    a.y += math_mul_fixed(0x10000 - t, car->unk8EC[i]);
                    a.x += car->off[i].a;
                    a.y += car->off[i].b;
                    pose[i].v[0] = a;
                }
            }
        }
    }
}
