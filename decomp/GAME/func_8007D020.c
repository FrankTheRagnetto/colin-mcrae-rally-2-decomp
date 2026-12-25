/* math_level_transform - Straightens a direction so that its up points straight up, keeping where it faces on the flat; used to keep the chase camera level. (a best reading, not sure) */
typedef int s32;
typedef struct { s32 x, y, z; } V3;
extern V3 D_8005B2A0;
void math_get_matrix_z_axis(V3 *, void *);
void math_set_matrix_x_axis(V3 *, void *);
void math_set_matrix_z_axis(V3 *, void *);
void math_set_matrix_y_axis(V3 *, void *);
void math_cross_product(V3 *, V3 *, V3 *);
s32 math_vector_length(V3 *);
void math_divide_vector(V3 *, V3 *, s32);

void math_level_transform(void *arg0) {
    V3 x;
    V3 z;
    V3 y = D_8005B2A0;

    math_get_matrix_z_axis(&z, arg0);
    math_cross_product(&x, &y, &z);
    math_divide_vector(&x, &x, math_vector_length(&x));
    math_cross_product(&z, &x, &y);
    math_set_matrix_x_axis(&x, arg0);
    math_set_matrix_y_axis(&y, arg0);
    math_set_matrix_z_axis(&z, arg0);
}
