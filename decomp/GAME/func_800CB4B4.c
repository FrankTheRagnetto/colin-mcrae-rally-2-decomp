/* trk_set_start_lights_placement - Stores where the starting lights stand and which way they face, as read from the stage's files. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
extern V D_800E263C;
void func_8002E2A8(V *, V *);
void math_set_matrix_x_axis(V *, V *);
void math_set_matrix_z_axis(V *, V *);
void math_set_matrix_y_axis(V *, V *);

void trk_set_start_lights_placement(V *arg0) {
    V v;

    v = arg0[0];
    math_set_matrix_x_axis(&v, &D_800E263C);
    v = arg0[1];
    math_set_matrix_y_axis(&v, &D_800E263C);
    v = arg0[2];
    math_set_matrix_z_axis(&v, &D_800E263C);
    v = arg0[3];
    func_8002E2A8(&v, &D_800E263C);
}
