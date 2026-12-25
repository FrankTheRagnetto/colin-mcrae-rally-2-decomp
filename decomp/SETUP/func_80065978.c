/* car_tilt_shown_body - Sets how the body of the shown car sits over its wheels: bent suspension makes it lean, and softer springs raise it, following the springs choice live while the player changes it. */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef int s32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 p0[0x48]; u8 mtx[0x72]; u16 flags; } Node;
typedef struct { s32 unk0; Node *node; } Obj;
typedef struct { Obj *obj; Vec v[4]; u8 p34[0x104]; } Body;
typedef struct { u8 p0[0x22C]; s32 h[4]; u8 p23C[0x40]; } Car;
typedef struct { u8 b[0x14]; } Item;
typedef struct { u8 p0[8]; Item items[1]; } List;
extern Body D_80079244[];
extern Car D_8007A150[];
s32 math_mul_fixed(s32, s32);
void math_cross_product(Vec *, Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
void math_divide_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
s32 math_vector_length(Vec *);
void func_8002E2A8(void *, void *);
void math_set_matrix_x_axis(void *, void *);
void math_set_matrix_z_axis(void *, void *);
void math_set_matrix_y_axis(void *, void *);
s32 menu_find_line_index(void *, s32);
s32 menu_get_setup_item(s32, s32);
s32 menu_get_service_page(void);
List *menu_service_get_main(void);
List *menu_service_get_setup_page(void);
#define ADD(d, a, b) d.x = a.x + b.x; d.y = a.y + b.y; d.z = a.z + b.z
#define SUB(d, a, b) d.x = a.x - b.x; d.y = a.y - b.y; d.z = a.z - b.z
#define SET(d, a, b, c) d.x = a; d.y = b; d.z = c

void car_tilt_shown_body(s32 arg0) {
    s32 h[4];
    Vec m[3];
    Vec q[3];
    Vec e1, e2, n1, n2;
    Car *car = &D_8007A150[arg0];
    Body *body = &D_80079244[arg0];
    s32 i, t, a, b;

    if (menu_get_service_page() == 1 && menu_service_get_main()->items[menu_find_line_index(menu_service_get_main(), 1)].b[0x13] == 2) {
        t = math_mul_fixed(menu_service_get_setup_page()->items[0].b[0x13] << 16, 0x1999);
    } else {
        t = math_mul_fixed((s8)menu_get_setup_item(arg0, 2) << 16, 0x1999);
    }
    t = math_mul_fixed(0x10000 - t, 0x1999);
    for (i = 0; i < 4; i++) {
        h[i] = car->h[i] + t;
        if (h[i] < -0x1999) {
            h[i] = -0x1999;
        }
    }
    a = math_mul_fixed(0x8000, h[2] + h[3]);
    b = math_mul_fixed(0x8000, h[0] + h[1]);
    q[0] = body->v[0];
    q[1] = body->v[1];
    q[2] = body->v[2];
    q[0].y = h[0];
    q[1].y = h[1];
    q[2].z = 0;
    q[2].y = a;
    SUB(e1, q[1], q[0]);
    SUB(e2, q[2], q[0]);
    math_cross_product(&n1, &e1, &e2);
    math_divide_vector(&n1, &n1, math_vector_length(&n1));
    if (n1.y < 0) {
        math_scale_vector(&n1, &n1, 0xFFFF0000);
    }
    q[0] = body->v[2];
    q[1] = body->v[3];
    q[2] = body->v[0];
    q[0].y = h[2];
    q[1].y = h[3];
    q[2].z = 0;
    q[2].y = b;
    SUB(e1, q[1], q[0]);
    SUB(e2, q[2], q[0]);
    math_cross_product(&n2, &e1, &e2);
    math_divide_vector(&n2, &n2, math_vector_length(&n2));
    if (n2.y < 0) {
        math_scale_vector(&n2, &n2, 0xFFFF0000);
    }
    SET(m[0], 0x10000, 0, 0);
    SET(m[1], 0, 0x10000, 0);
    SET(m[2], 0, 0, 0x10000);
    ADD(e1, n1, n2);
    math_divide_vector(&n1, &e1, math_vector_length(&e1));
    m[1] = n1;
    math_scale_vector(&e1, &m[1], math_dot_product(&m[0], &m[1]));
    SUB(e1, m[0], e1);
    math_divide_vector(&m[0], &e1, math_vector_length(&e1));
    math_cross_product(&e1, &m[0], &m[1]);
    math_divide_vector(&m[2], &e1, math_vector_length(&e1));
    t = math_mul_fixed(0x8000, b + a);
    SET(e1, 0, t, 0);
    body->obj->node->flags &= ~2;
    math_set_matrix_x_axis(&m[0], body->obj->node->mtx);
    math_set_matrix_y_axis(&m[1], body->obj->node->mtx);
    math_set_matrix_z_axis(&m[2], body->obj->node->mtx);
    func_8002E2A8(&e1, body->obj->node->mtx);
}
