/* car_sort_model_parts_rivals - In arcade races with rivals, decides for each car which of its 13 model pieces are drawn in front of which, depending on the side the camera sees. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r[3]; } Mat;
typedef struct { s32 m[3][3]; Vec t; } Frame;
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
typedef struct Obj { s32 f0; struct Obj *next; struct Obj *child; u8 p[0x3C]; s32 f48[9]; Vec pos; } Obj;
typedef struct {
    u8 p0[0x6D8];
    Obj *f6D8;
    u8 p6DC[0x14];
    Frame *f6F0;
    u8 p6F4[0x4];
    Obj *f6F8;
    u8 p6FC[0x3BF];
    s8 fABB;
} Car;
typedef struct { Obj *o[13]; u8 b[13]; } Lamps;
extern Lamps *D_800D8F50[];
extern Car *D_800DE5D0[];
s32 math_mul_fixed(s32, s32);
void math_rotate_vector_inverse(Vec *, Vec *, Frame *);
void gfx_set_part_draw_order(Obj *, s8);
s32 race_get_view_count(void);
void math_get_matrix_z_axis(Vec *, s32 *);
s32 cam_get_view_kind(u8);
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define AB(x) ((x) >= 0 ? (x) : -(x))
typedef u8 T;

void car_sort_model_parts_rivals(s32 arg0, Obj *arg1, s32 arg2) {
    Vec n;
    Vec d;
    Vec d2;
    Lamps *l;
    Car *car;
    s32 kind;
    Obj *o;
    u8 right, front, back, left, top;
    T v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12;

    right = 0;
    front = 0;
    back = 0;
    left = 0;
    l = D_800D8F50[arg0];
    car = D_800DE5D0[arg0];
    o = car->f6D8;
    kind = car->fABB;
    v0 = l->b[0] + 2;
    v1 = l->b[1] + 2;
    v2 = l->b[2] + 2;
    v3 = l->b[3] + 2;
    v4 = l->b[4];
    v5 = l->b[5] + 1;
    v6 = l->b[6] - 1;
    v7 = l->b[7] + 5;
    v8 = l->b[8] - 3;
    v9 = l->b[9];
    v10 = l->b[10];
    v11 = l->b[11];
    v12 = l->b[12] - 2;
    d.x = arg1->pos.x - o->pos.x;
    d.y = arg1->pos.y - o->pos.y;
    d.z = arg1->pos.z - o->pos.z;
    d2 = d;
    math_rotate_vector_inverse(&d, &d, car->f6F0);
    math_get_matrix_z_axis(&n, arg1->f48);
    n.x = -n.x;
    n.y = -n.y;
    n.z = -n.z;
    math_rotate_vector_inverse(&n, &n, car->f6F0);
    top = 0;
    if (n.x > 0 && ABS(n.z) < n.x) {
        right = 1;
    } else if (n.x < 0 && ABS(n.z) < AB(n.x)) {
        left = 1;
    } else if (n.z > 0) {
        front = 1;
    } else {
        back = 1;
    }
    if (math_mul_fixed(n.y, n.y) > math_mul_fixed(n.x, n.x) + math_mul_fixed(n.z, n.z) && n.y < 0) {
        top = 1;
    }
    if (right) {
        v10 += 1;
        v8 += 2;
        v11 += 2;
        v6 += 1;
        v9 += 1;
        v7 += 1;
    } else if (left) {
        v2 -= 1;
        v3 -= 1;
    }
    if (n.y < 0) {
        if (front) {
            v0 -= 2;
            v2 -= 2;
        } else if (back) {
            v3 -= 2;
            v1 -= 2;
        }
    }
    if (d.y < 0) {
        v8 = l->b[8] + 3;
    }
    if (top || (!right && d.y < 0)) {
        v4 += 2;
    }
    if (n.x < 0 && kind == 8) {
        v8 -= 2;
        v10 -= 1;
    }
    v0 += 0x20;
    v1 += 0x20;
    v2 += 0x20;
    v3 += 0x20;
    v4 += 0x20;
    v5 += 0x20;
    v6 += 0x20;
    v7 += 0x20;
    v8 += 0x20;
    v9 += 0x20;
    v10 += 0x20;
    v11 += 0x20;
    v12 += 0x20;
    if (arg0 < (u8)race_get_view_count() && cam_get_view_kind(arg0) == 2 && arg2 == arg0) {
        v4 -= 0x20;
        v5 -= 0x20;
    }
    gfx_set_part_draw_order(l->o[0], v0);
    gfx_set_part_draw_order(l->o[1], v1);
    gfx_set_part_draw_order(l->o[2], v2);
    gfx_set_part_draw_order(l->o[3], v3);
    gfx_set_part_draw_order(l->o[4], v4);
    gfx_set_part_draw_order(l->o[5], v5);
    gfx_set_part_draw_order(l->o[6], v6);
    gfx_set_part_draw_order(l->o[7], v7);
    gfx_set_part_draw_order(l->o[8], v8);
    gfx_set_part_draw_order(l->o[9], v9);
    gfx_set_part_draw_order(l->o[10], v10);
    gfx_set_part_draw_order(l->o[11], v11);
    gfx_set_part_draw_order(l->o[12], v12);
    if (car->f6F8) {
        Obj *q;
        gfx_set_part_draw_order(car->f6F8, v6);
        q = car->f6F8->child;
        if (q) {
            Obj *c = q;
            do {
                gfx_set_part_draw_order(c, v6);
                c = c->next;
            } while (c);
        }
    }
}
