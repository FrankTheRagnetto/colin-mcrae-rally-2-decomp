/* trk_create_start_lights - Builds the starting lights: works out where each lamp hangs on the start gantry, creates its glow (two per lamp on some stages) and leaves them all off. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[9]; Vec t; } Mtx;
typedef struct { s32 a, b; } Pair;
extern Vec D_8005BC18;
extern Pair D_800D89D4[][8];
extern s32 D_800D8AD4[];
extern s32 D_800D8AE4[][8];
extern s32 D_800D8C44[];
extern s32 D_800D8C54[][3];
extern u16 D_800D8C84[];
extern Mtx D_800E260C;
extern Mtx D_800E263C;
extern s8 D_800E266C;
extern s32 D_800E2670[];
extern s32 D_800E267C;
extern s32 D_800E2680[][3];
extern s8 D_800E26E0;
extern s8 D_800E26E4;
extern s32 D_800E26E8;
void sys_fill_memory(void *, s32, s32);
void math_get_matrix_position(Vec *, Mtx *);
u8 track_get_stage(void);
u8 track_get_rally(void);
void math_get_matrix_x_axis(Vec *, Mtx *);
void math_get_matrix_y_axis(Vec *, Mtx *);
void math_get_matrix_z_axis(Vec *, Mtx *);
void math_set_matrix_x_axis(Vec *, Mtx *);
void math_set_matrix_y_axis(Vec *, Mtx *);
void math_set_matrix_z_axis(Vec *, Mtx *);
s32 math_vector_length(Vec *);
void math_divide_vector(Vec *, Vec *, s32);
void math_scale_vector(Vec *, Vec *, s32);
void math_rotate_vector(Vec *, Vec *, Mtx *);
s32 math_mul_fixed(s32, s32);
s32 gfx_create_glow(s32, Vec *, Vec *, Vec *, s32, s32, s32, s32, s32, s32, s32, Vec *, s32);
void gfx_switch_glow(s32, s32);

void trk_create_start_lights(void) {
    Vec pos;
    Vec dir;
    Vec up;
    Vec zero;
    Vec p[8];
    Vec off;
    Vec v;
    Vec size;
    Mtx *m;
    s32 i;
    s32 bit;

    up = D_8005BC18;
    sys_fill_memory(&zero, 0, 12);
    D_800E26E4 = 0;
    m = &D_800E263C;
    if (m == 0) {
        return;
    }
    math_get_matrix_position(&pos, m);
    if (pos.x == 0 && pos.y == 0 && pos.z == 0) {
        return;
    }
    bit = 1 << track_get_stage();
    if (track_get_stage() == 10) {
        if (track_get_rally() == 3) {
            D_800E267C = 7;
            D_800E26E8 = 2;
        } else {
            D_800E267C = 7;
            D_800E26E8 = 3;
        }
    } else if (D_800D8C84[track_get_rally()] & bit) {
        D_800E267C = 8;
        D_800E26E8 = 1;
    } else {
        D_800E267C = 7;
        D_800E26E8 = 0;
    }
    math_get_matrix_x_axis(&v, m);
    size.x = math_vector_length(&v);
    math_divide_vector(&v, &v, size.x);
    math_set_matrix_x_axis(&v, &D_800E260C);
    math_get_matrix_y_axis(&v, m);
    size.y = math_vector_length(&v);
    math_divide_vector(&v, &v, size.y);
    math_set_matrix_y_axis(&v, &D_800E260C);
    math_get_matrix_z_axis(&v, m);
    size.z = math_vector_length(&v);
    math_divide_vector(&v, &v, size.z);
    math_set_matrix_z_axis(&v, &D_800E260C);
    math_rotate_vector(&dir, &up, &D_800E260C);
    math_divide_vector(&dir, &dir, math_vector_length(&dir));
    math_get_matrix_x_axis(&off, m);
    math_scale_vector(&off, &off, D_800D8C44[D_800E26E8]);
    for (i = 0; i < D_800E267C; i++) {
        v.x = math_mul_fixed(D_800D89D4[D_800E26E8][i].a, size.x);
        v.y = math_mul_fixed(D_800D89D4[D_800E26E8][i].b, size.y);
        v.z = math_mul_fixed(D_800D8AD4[D_800E26E8], size.z);
        math_rotate_vector(&p[i], &v, &D_800E260C);
        (&p[i])->x += (&pos)->x; (&p[i])->y += (&pos)->y; (&p[i])->z += (&pos)->z;
        D_800E2680[i][0] = gfx_create_glow(2, &p[i], &dir, &zero,
            math_mul_fixed(size.x, D_800D8C54[D_800E26E8][D_800D8AE4[D_800E26E8][i]]),
            math_mul_fixed(size.x, D_800D8C54[D_800E26E8][D_800D8AE4[D_800E26E8][i]]),
            D_800E2670[D_800D8AE4[D_800E26E8][i]], D_800E2670[D_800D8AE4[D_800E26E8][i]], 0, 0, 0, &dir, 0);
        if (D_800D8C44[D_800E26E8] != 0) {
            (&p[i])->x += (&off)->x; (&p[i])->y += (&off)->y; (&p[i])->z += (&off)->z;
            D_800E2680[i][1] = gfx_create_glow(2, &p[i], &dir, &zero,
                math_mul_fixed(size.x, D_800D8C54[D_800E26E8][D_800D8AE4[D_800E26E8][i]]),
                math_mul_fixed(size.x, D_800D8C54[D_800E26E8][D_800D8AE4[D_800E26E8][i]]),
                D_800E2670[D_800D8AE4[D_800E26E8][i]], D_800E2670[D_800D8AE4[D_800E26E8][i]], 0, 0, 0, &dir, 0);
        }
        D_800E2680[i][2] = 0;
        gfx_switch_glow(D_800E2680[i][0], 0);
        if (D_800D8C44[D_800E26E8] != 0) {
            gfx_switch_glow(D_800E2680[i][1], 0);
        }
    }
    D_800E266C = 0;
    D_800E26E0 = 1;
    D_800E26E4 = 1;
}
