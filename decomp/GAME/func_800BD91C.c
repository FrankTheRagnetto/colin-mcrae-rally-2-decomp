/* trk_launch_hit_object - Starts the movement of a roadside object the car has just hit: thin ones fly off if the car is fast (over about 50 mph), the others just tip over. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s16 x0, x2, x4, w, d, h; } Dim;
typedef struct { u8 pad0[8]; Dim *dim; u8 padC[0x13]; u8 rot; } Kind;
typedef struct { s32 k; V pos; } NodeP;
typedef struct { u8 pad0[0x10]; Kind *kind; } Node;
typedef struct { Node *node; s32 b; } Ref;
typedef struct { u8 pad0[0x10]; s32 model; u8 pad14[0x34]; s32 mtx[27]; u8 xB4, xB5; } Obj;
typedef struct {
    Ref *ref; Obj *obj; s32 state, type;
    V n, spin, vel; s32 x34, x38, x3C, w, h, d, x4C, zone; s16 x54; u8 x56;
} Hit;
typedef struct { u8 pad0[0x3C4]; V vel; u8 pad3D0[0x35C]; s32 speed; } Car;
typedef struct { s32 x, z; u8 pad8[0x14]; } Zone;
extern s16 D_80013140[];
extern Zone *D_8005837C;
extern s32 D_800D6EC0;
extern u8 *D_800D732C;
extern s32 *D_800D7330;
extern s32 *D_800D7334;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector_inverse(V *, V *, s32 *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_vector_length(V *);
void gfx_set_node_position(Obj *, V *);
void math_set_matrix_x_axis(V *, s32 *);
void math_set_matrix_z_axis(V *, s32 *);
void math_set_matrix_y_axis(V *, s32 *);
s32 trk_get_ground_height(V *, V *, s16 *, s16 *, s32);
Car *car_get(s32);
s32 trk_get_all_knockable_objects(Ref **);
void trk_get_object_position(V *, Hit *);

void trk_launch_hit_object(Hit *arg0, s32 arg1) {
    V pos, d, e, unused, v;
    Ref *list;
    s16 a, b;
    Car *car;
    s32 i, k, n, y;
    s32 ang;
    u8 roll, stick;

    a = -1;
    b = 0;
    car = car_get(arg1);
    n = trk_get_all_knockable_objects(&list);
    k = -1;
    y = 0;
    for (i = 0; i < n; i++) {
        if (&list[i] == arg0->ref) {
            k = i;
            i = n;
        }
    }
    if (k >= 0) {
        arg0->type = D_800D7334[D_800D732C[k]];
        arg0->obj->xB4 = 0;
        arg0->obj->model = D_800D7330[D_800D732C[k]];
        arg0->obj->xB5 = 1 << arg1;
        trk_get_object_position(&pos, arg0);
        pos.x += D_8005837C[arg0->zone].x;
        pos.z += D_8005837C[arg0->zone].z;
        gfx_set_node_position(arg0->obj, &pos);
        ang = arg0->ref->node->kind->rot << 4;
        d.x = D_80013140[ang] * 4;
        d.y = 0;
        d.z = D_80013140[(ang + 0x400) & 0xFFF] * 4;
        math_set_matrix_x_axis(&d, arg0->obj->mtx);
        d.x = 0;
        d.y = 0x10000;
        d.z = 0;
        math_set_matrix_y_axis(&d, arg0->obj->mtx);
        d.x = -(D_80013140[(ang + 0x400) & 0xFFF] * 4);
        d.y = 0;
        d.z = D_80013140[ang] * 4;
        math_set_matrix_z_axis(&d, arg0->obj->mtx);
        stick = 0; roll = 0;
        if (arg0->type == 1) roll = 1;
        else if (arg0->type == 0) {
            if (car->speed > 0xC000) stick = 1;
            else roll = 1;
        }
        if (roll) {
            trk_get_ground_height(&pos, &arg0->n, &a, &b, y);
            v = car->vel;
            if (car->speed > 0x8000) {
                math_divide_vector(&v, &v, car->speed);
                math_scale_vector(&v, &v, 0x8000);
            }
            math_rotate_vector_inverse(&d, &v, arg0->obj->mtx);
            e.x = math_mul_fixed(d.z, 0x10000);
            e.y = 0;
            e.z = -math_mul_fixed(d.x, 0x10000);
            if (arg0->type == 0) e.z = 0;
            math_scale_vector(&arg0->spin, &e, D_800D6EC0);
            arg0->state = 1;
        } else if (stick) {
            v = car->vel;
            math_rotate_vector_inverse(&d, &v, arg0->obj->mtx);
            e.x = -math_mul_fixed(d.z, 0x6666);
            e.y = 0;
            e.z = math_mul_fixed(d.x, 0x6666);
            math_scale_vector(&arg0->spin, &e, D_800D6EC0);
            math_scale_vector(&arg0->vel, &v, 0xCCCC);
            arg0->vel.y = math_vector_length(&v);
            arg0->vel.y = math_mul_fixed(arg0->vel.y, 0x4CCC);
            arg0->w = math_mul_fixed(arg0->ref->node->kind->dim->w << 8, 0x8000);
            arg0->h = math_mul_fixed(arg0->ref->node->kind->dim->h << 8, 0x8000);
            arg0->d = math_mul_fixed(arg0->ref->node->kind->dim->d << 8, 0x8000);
            arg0->x54 = -1;
            arg0->x34 = 0;
            arg0->x38 = arg0->h;
            arg0->x3C = 0;
            arg0->x4C = 0;
            arg0->x56 = 0;
            arg0->state = 2;
        }
    } else {
        arg0->obj->xB4 = 3;
    }
}
