/* car_handle_impact - Handles one knock to a car: plays the bang, shakes the pad, dents the body, and wears the parts near the hit according to how hard it was. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { V r, u, f; } M;
typedef struct {
    u8 pad0[0x2A4]; V pos; u8 pad2B0[0x2D0]; V vel; u8 pad58C[0x164]; M *m; u8 pad6F4[0x3C6];
    s8 id; u8 padABB[0x3B]; u8 xAF6;
} Car;
typedef struct { u8 pad0[0x45C]; s32 x45C; u8 pad460[0x24]; } Model;
typedef struct { V p, n, up; s32 x24, force; u8 kind; Car *car; s32 x34, x38, x3C; } Hit;
extern Model *D_800D6F60;
extern s32 D_800D6F70[];
extern s32 D_800D6F7C[];
extern u32 D_800DB5EC[];
extern Hit D_800DB5F4;
extern u8 D_800DB6E0[];
s32 math_mul_fixed(s32, s32);
void math_rotate_vector_inverse(V *, V *, M *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
u8 race_get_view_count(void);
u32 sys_get_clock_hundredths(void);
void car_build_body_outline(Car *, Model *);
void car_dent_body_flat(void);
void car_dent_body_round(void);
void car_store_impact(void);
void car_add_zone_damage(Car *, s32);
void car_apply_damage_to_parts(Car *);
void car_break_small_parts(Car *, s32);
void pad_vibrate_on_impact(Car *, V *, s32);
void snd_play_impact(s32, s32, s32);
void snd_play_body_scrape(s32, s32, u8, s32);

static inline void getUp(Car *c, V *o) {
    o->x = c->m->u.x;
    o->y = c->m->u.y;
    o->z = c->m->u.z;
}

void car_handle_impact(Car *arg0, V *arg1, V *arg2, s32 arg3, u8 arg4, u8 arg5) {
    V d, e;
    s32 v, force, k;

    force = 0;
    if (!arg5) {
        v = math_vector_length(&arg0->vel);
        if (v > 0x10000) v = 0x10000;
        if (v < 0) v = 0;
        if (arg0->id < race_get_view_count()) {
            if (arg0->xAF6 != 0) {
                if (sys_get_clock_hundredths() - D_800DB5EC[arg0->id] > 10) {
                    snd_play_impact(arg0->id, v, arg0->id);
                    D_800DB5EC[arg0->id] = sys_get_clock_hundredths();
                }
            } else {
                snd_play_body_scrape(arg0->id, v, 0, arg0->id);
            }
        }
        if (!arg5) pad_vibrate_on_impact(arg0, &arg0->vel, 1);
    }
    if (D_800D6F60[arg0->id].x45C == 0 || D_800DB6E0[arg0->id] == 0) return;
    if (!arg5) {
        D_800DB5F4.force = math_vector_length(&arg0->vel);
        if (D_800DB5F4.force <= D_800D6F70[arg4]) return;
        D_800DB5F4.force = math_mul_fixed(D_800DB5F4.force, D_800D6F7C[arg4]);
        if (D_800DB5F4.force > 0x10000) D_800DB5F4.force = 0x10000;
        D_800DB5F4.kind = arg4;
        getUp(arg0, &D_800DB5F4.up);
        force = D_800DB5F4.force;
    }
    D_800DB5F4.car = arg0;
    switch (D_800DB5F4.kind) {
    case 0:
        if (!arg5) {
            math_rotate_vector_inverse(&D_800DB5F4.n, arg2, arg0->m);
            e.x = arg1->x - arg0->pos.x;
            e.y = arg1->y - arg0->pos.y;
            e.z = arg1->z - arg0->pos.z;
            math_scale_vector(&e, arg2, math_dot_product(&e, arg2));
            math_rotate_vector_inverse(&D_800DB5F4.p, &e, arg0->m);
            car_store_impact();
        }
        D_800DB5F4.x34 = math_mul_fixed(D_800DB5F4.force, 0x5999);
        D_800DB5F4.x38 = math_mul_fixed(D_800DB5F4.force, 0x9999);
        D_800DB5F4.x3C = math_mul_fixed(D_800DB5F4.force, 0xB333);
        car_build_body_outline(arg0, &D_800D6F60[arg0->id]);
        car_dent_body_flat();
        break;
    case 1:
        if (arg3 < 0x4000) arg3 = 0x4000;
        if (!arg5) {
            D_800DB5F4.x24 = arg3;
            e.x = arg1->x - arg0->pos.x;
            e.y = arg1->y - arg0->pos.y;
            e.z = arg1->z - arg0->pos.z;
            math_rotate_vector_inverse(&D_800DB5F4.p, &e, arg0->m);
            math_rotate_vector_inverse(&D_800DB5F4.n, arg2, arg0->m);
            car_store_impact();
        }
        k = math_mul_fixed(D_800DB5F4.force, 0x8000);
        if (k > arg3) k = arg3;
        D_800DB5F4.x34 = k;
        D_800DB5F4.x38 = k;
        D_800DB5F4.x3C = k;
        car_build_body_outline(arg0, &D_800D6F60[arg0->id]);
        car_dent_body_round();
        break;
    default:
        if (!arg5) {
            d.x = arg0->pos.x - arg1->x;
            d.y = arg0->pos.y - arg1->y;
            d.z = arg0->pos.z - arg1->z;
            d.y = 0;
            math_divide_vector(&d, &d, math_vector_length(&d));
            e.x = arg1->x - arg0->pos.x;
            e.y = arg1->y - arg0->pos.y;
            e.z = arg1->z - arg0->pos.z;
            math_rotate_vector_inverse(&D_800DB5F4.p, &e, arg0->m);
            math_rotate_vector_inverse(&D_800DB5F4.n, &d, arg0->m);
            car_store_impact();
        }
        D_800DB5F4.x24 = 0x4000;
        k = math_mul_fixed(D_800DB5F4.force, 0x8000);
        if (k > D_800DB5F4.x24) k = D_800DB5F4.x24;
        D_800DB5F4.x34 = k;
        D_800DB5F4.x38 = k;
        D_800DB5F4.x3C = k;
        car_build_body_outline(arg0, &D_800D6F60[arg0->id]);
        car_dent_body_round();
        break;
    }
    if (!arg5) {
        car_add_zone_damage(arg0, force);
        car_apply_damage_to_parts(arg0);
        car_break_small_parts(arg0, 0);
    }
}
