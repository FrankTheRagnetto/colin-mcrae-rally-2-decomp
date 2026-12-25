/* cam_prepare_chase_view - Gives a new chase camera its starting direction: the same as the previous chase camera on that car, or else straight behind the car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { u8 id, p, kind, q; s32 t; } O;
extern V D_800DA718[];
extern V D_800DA748[];
void math_get_matrix_x_axis(V *, void *);
void math_get_matrix_y_axis(V *, void *);

void cam_prepare_chase_view(O *arg0, O *arg1, void *arg2) {
    if (arg1->kind == arg0->kind && (arg1->t == 4 || arg1->t == 5 || arg1->t == 6)) {
        D_800DA718[arg0->id] = D_800DA718[arg1->id];
        D_800DA748[arg0->id] = D_800DA748[arg1->id];
    } else {
        math_get_matrix_y_axis(&D_800DA718[arg0->id], arg2);
        math_get_matrix_x_axis(&D_800DA748[arg0->id], arg2);
    }
}
