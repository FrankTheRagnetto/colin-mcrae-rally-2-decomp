/* car_attach_loose_panel - Ties a body panel of the model to a free loose-panel record and saves its starting placement and direction, ready to swing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 x, y, z; } V;
typedef struct { V v[4]; } M;
typedef struct { u8 p[0x48]; M a; M b; } O;
typedef struct { u8 p0[0x6DC]; O *o; u8 p1[0xABA - 0x6E0]; s8 id; } C;
typedef struct { O *o; M *a; M *b; u8 p[0x78 - 0xC]; V x, y, z; } G;
extern O *D_800DA414[][6];
extern C *D_800DA540;
extern G *D_800DA548;
void math_get_matrix_x_axis(V *, M *);
void math_get_matrix_y_axis(V *, M *);
void math_get_matrix_z_axis(V *, M *);

s32 car_attach_loose_panel(s32 arg0) {
    O *o;

    if (D_800DA548->o == NULL) {
        o = D_800DA414[arg0][D_800DA540->id];
        if (o != NULL) {
            D_800DA548->o = o;
            D_800DA548->a = &D_800DA548->o->a;
            D_800DA548->b = &D_800DA548->o->b;
            *D_800DA548->b = D_800DA540->o->b;
            math_get_matrix_x_axis(&D_800DA548->x, &D_800DA548->o->a);
            math_get_matrix_y_axis(&D_800DA548->y, &D_800DA548->o->a);
            math_get_matrix_z_axis(&D_800DA548->z, &D_800DA548->o->a);
            return 1;
        }
    }
    return 0;
}
