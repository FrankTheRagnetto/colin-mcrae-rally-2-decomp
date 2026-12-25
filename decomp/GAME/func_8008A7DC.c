/* car_tilt_body_on_springs - Works out how the body sits on its four springs, leaning and rising or dropping at each corner, and builds the tilted position used to draw the bodywork. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct {
    u8 pad0[0x1E4]; V c[4]; u8 pad214[0x90]; V pos; u8 pad2B0[0x78]; V x328; u8 pad334[0x3BC]; void *x6F0; void *x6F4;
    u8 pad6F8[0x238]; s32 x930[8]; s32 x950[12]; s32 x980[4];
} Car;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(V *, V *, void *);
void math_cross_product(V *, V *, V *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
u8 race_is_cheat_on(s32);
void math_get_matrix_x_axis(V *, void *);
void math_get_matrix_y_axis(V *, void *);
void math_get_matrix_z_axis(V *, void *);
void func_8002E2A8(V *, void *);
void math_set_matrix_x_axis(V *, void *);
void math_set_matrix_z_axis(V *, void *);
void math_set_matrix_y_axis(V *, void *);

void car_tilt_body_on_springs(void) {
    s32 h[4];
    V p[3];
    V ax[3];
    V n1, n2, a, b, c;
    s32 i, back, front;

    for (i = 0; i < 4; i++) {
        h[i] = D_800DB1CC->x980[i] + (D_800DB1CC->x950[i] + D_800DB1CC->x930[i]);
        if (race_is_cheat_on(6)) {
            if (h[i] < -0x5999) {
                h[i] = -0x5999;
            }
        } else {
            if (h[i] < -0x1999) {
                h[i] = -0x1999;
            }
        }
    }
    back = math_mul_fixed(0x8000, h[2] + h[3]);
    front = math_mul_fixed(0x8000, h[0] + h[1]);
    p[0] = D_800DB1CC->c[0];
    p[1] = D_800DB1CC->c[1];
    p[2] = D_800DB1CC->c[2];
    p[0].y = h[0];
    p[1].y = h[1];
    p[2].z = 0;
    p[2].y = back;
    a.x = p[1].x - p[0].x;
    a.y = p[1].y - p[0].y;
    a.z = p[1].z - p[0].z;
    b.x = p[2].x - p[0].x;
    b.y = p[2].y - p[0].y;
    b.z = p[2].z - p[0].z;
    math_cross_product(&n1, &a, &b);
    math_divide_vector(&n1, &n1, math_vector_length(&n1));
    if (n1.y < 0) {
        n1.y = -n1.y;
        n1.x = -n1.x;
        n1.z = -n1.z;
    }
    p[0] = D_800DB1CC->c[2];
    p[1] = D_800DB1CC->c[3];
    p[2] = D_800DB1CC->c[0];
    p[0].y = h[2];
    p[1].y = h[3];
    p[2].z = 0;
    p[2].y = front;
    a.x = p[1].x - p[0].x;
    a.y = p[1].y - p[0].y;
    a.z = p[1].z - p[0].z;
    b.x = p[2].x - p[0].x;
    b.y = p[2].y - p[0].y;
    b.z = p[2].z - p[0].z;
    math_cross_product(&n2, &a, &b);
    math_divide_vector(&n2, &n2, math_vector_length(&n2));
    if (n2.y < 0) {
        n2.y = -n2.y;
        n2.x = -n2.x;
        n2.z = -n2.z;
    }
    a.x = n1.x + n2.x;
    a.y = n1.y + n2.y;
    a.z = n1.z + n2.z;
    math_divide_vector(&a, &a, math_vector_length(&a));
    math_rotate_vector(&c, &a, D_800DB1CC->x6F0);
    math_get_matrix_x_axis(&ax[0], D_800DB1CC->x6F4);
    math_get_matrix_y_axis(&ax[1], D_800DB1CC->x6F4);
    math_get_matrix_z_axis(&ax[2], D_800DB1CC->x6F4);
    ax[1] = c;
    math_scale_vector(&a, &ax[1], math_dot_product(&ax[0], &ax[1]));
    a.x = ax[0].x - a.x;
    a.y = ax[0].y - a.y;
    a.z = ax[0].z - a.z;
    math_divide_vector(&ax[0], &a, math_vector_length(&a));
    math_cross_product(&a, &ax[0], &ax[1]);
    math_divide_vector(&ax[2], &a, math_vector_length(&a));
    math_scale_vector(&a, &D_800DB1CC->x328, math_mul_fixed(0x8000, front + back));
    a.x += D_800DB1CC->pos.x;
    a.y += D_800DB1CC->pos.y;
    a.z += D_800DB1CC->pos.z;
    math_set_matrix_x_axis(&ax[0], D_800DB1CC->x6F4);
    math_set_matrix_y_axis(&ax[1], D_800DB1CC->x6F4);
    math_set_matrix_z_axis(&ax[2], D_800DB1CC->x6F4);
    func_8002E2A8(&a, D_800DB1CC->x6F4);
}
