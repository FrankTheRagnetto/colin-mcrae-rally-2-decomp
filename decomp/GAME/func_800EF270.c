/* car_move_cheat_shots - Moves the shots fired with the bonus cheat along the ground, half a metre up, leaving a trail of particles behind them, and fades each one out after about two seconds. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V;
extern s32 D_800D6EC0;
extern u8 D_800EFA70[];
extern s32 D_800EFA84[];
extern s32 D_800EFA9C[];
extern V D_800EFAE4[];
extern V D_800EFBBC[];
extern void *D_800EFC94[];
extern s32 D_800EFCDC[];
extern V D_800EFD24[];
extern s16 D_800EFDFC[];
s32 math_mul_fixed(s32, s32);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
void gfx_move_glow(void *, V *, V *);
void gfx_switch_glow(void *, s8);
void gfx_set_glow_ground(void *, V *, V *, s32);
void gfx_set_glow_brightness(void *, s32);
s32 rand(void);
void gfx_spawn_particle(s32, V *, V *, s32, s32, s32, s32, s32);
s32 trk_get_ground_at_point(V *, V *, s16 *, s16 *, s16 *, s32);

void car_move_cheat_shots(void) {
    V t, n, r, u, d;
    s16 tmp;
    s32 i, j, k;

    for (j = 0; j < 6; j++) {
        if (D_800EFA84[j] > 0) {
            D_800EFA84[j] -= D_800D6EC0;
            if (D_800EFA84[j] < 0) D_800EFA84[j] = 0;
        }
    }
    for (i = 0; i < 18; i++) {
        if (D_800EFA70[i] != 0) {
            D_800EFA9C[i] -= D_800D6EC0;
            if (D_800EFA9C[i] <= 0) {
                D_800EFA70[i] = 0;
            } else {
                d = D_800EFAE4[i];
                D_800EFAE4[i].x += D_800EFBBC[i].x;
                D_800EFAE4[i].y += D_800EFBBC[i].y;
                D_800EFAE4[i].z += D_800EFBBC[i].z;
                D_800EFCDC[i] = trk_get_ground_at_point(&D_800EFAE4[i], &D_800EFD24[i], &D_800EFDFC[i], &tmp, &tmp, D_800EFCDC[i]);
                D_800EFAE4[i].y = D_800EFCDC[i] + 0x8000;
                d.x = D_800EFAE4[i].x - d.x;
                d.y = D_800EFAE4[i].y - d.y;
                d.z = D_800EFAE4[i].z - d.z;
                math_divide_vector(&n, &d, math_vector_length(&d));
                r.x = 0x8000 - (rand() & 0x7FFF) * 2;
                r.y = 0x8000 - (rand() & 0x7FFF) * 2;
                r.z = 0x8000 - (rand() & 0x7FFF) * 2;
                math_scale_vector(&u, &n, math_dot_product(&n, &r));
                r.x -= u.x;
                r.y -= u.y;
                r.z -= u.z;
                math_scale_vector(&n, &n, -0x8000);
                r.x += n.x;
                r.y += n.y;
                r.z += n.z;
                math_scale_vector(&r, &r, 0x4CCC);
                r.x += d.x;
                r.y += d.y;
                r.z += d.z;
                u.x = D_800EFAE4[i].x - r.x;
                u.y = D_800EFAE4[i].y - r.y;
                u.z = D_800EFAE4[i].z - r.z;
                gfx_spawn_particle(0x1F, &u, &r, D_800EFAE4[i].y - 0x50000, 0, 0, 0, 0);
                gfx_move_glow(D_800EFC94[i], &D_800EFAE4[i], &D_800EFAE4[i]);
                t = D_800EFAE4[i];
                t.y = D_800EFCDC[i];
                gfx_set_glow_ground(D_800EFC94[i], &t, &D_800EFD24[i], 0);
                if (D_800EFA9C[i] > 0x50000) {
                    gfx_set_glow_brightness(D_800EFC94[i], 0x10000);
                } else {
                    k = math_mul_fixed(D_800EFA9C[i], 0x3333);
                    if (k > 0x10000) k = 0x10000;
                    else if (k < 0) k = 0;
                    gfx_set_glow_brightness(D_800EFC94[i], k);
                }
            }
        }
        if (D_800EFA70[i] != 0) gfx_switch_glow(D_800EFC94[i], 1);
        else gfx_switch_glow(D_800EFC94[i], 0);
    }
}
