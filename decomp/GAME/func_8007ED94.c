/* cam_get_slide_offset - Measures how far the car's nose points away from where it is really travelling, so a trackside camera can shift its aim when the car slides. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 a[0x3C4]; V3 vel; u8 b[0x72C - 0x3D0]; s32 speed; } Car;
typedef struct { u8 a[0x48]; s32 k; u8 b[0x20]; } Cam;
extern s32 D_800DAEB4[];
extern Cam *D_800DAEC4;
void math_get_matrix_x_axis(V3 *, void *);
s32 math_vector_length(V3 *);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_mul_fixed(s32, s32);
void math_scale_vector(V3 *, V3 *, s32);

void cam_get_slide_offset(V3 *arg0, u8 *arg1, Car *arg2, void *arg3) {
    V3 v = arg2->vel;
    V3 w;
    s32 speed = arg2->speed;

    math_get_matrix_x_axis(&w, arg3);
    if (speed < 0x28F) {
        v.x = 0;
        v.y = 0;
        v.z = 0;
    } else {
        math_divide_vector(&v, &v, math_vector_length(&v));
        if (math_dot_product(&w, &v) < 0) {
            v.x = -v.x;
            v.y = -v.y;
            v.z = -v.z;
        }
    }
    arg0->x = w.x - v.x;
    arg0->y = w.y - v.y;
    arg0->z = w.z - v.z;
    math_scale_vector(arg0, arg0, math_mul_fixed(arg2->speed, D_800DAEC4[D_800DAEB4[*arg1]].k));
}
