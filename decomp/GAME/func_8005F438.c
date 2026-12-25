/* car_sort_model_parts - Decides which of the 13 pieces of the player's car model are drawn in front of which, depending on the side the camera sees, so that wheels and glass do not show through the body. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { void *o[13]; u8 b[13]; } Set;
typedef struct { u8 pad0[0x48]; u8 mtx[0x24]; V3 pos; } Cam;
typedef struct { u8 pad0[0x448]; V3 up; u8 pad454[0x284]; Cam *cam; u8 pad6DC[0x14]; s32 *mtx; u8 pad6F4[0x3C7]; s8 type; } Car;
extern Set *D_800D8F50[];
extern Car *D_800DE5D0[];
void math_rotate_vector_inverse(V3 *, V3 *, s32 *);
s32 math_mul_fixed(s32, s32);
s32 math_dot_product(V3 *, V3 *);
void gfx_set_part_draw_order(void *, s8);
void math_get_matrix_z_axis(V3 *, void *);
u8 race_get_view_count(void);
s32 cam_get_view_kind(u8);
#define ABS(v) ((v) < 0 ? -(v) : (v))

static __inline__ s32 lt(s32 z, s32 x) { return z >= 0 ? z < x : -z < x; }

void car_sort_model_parts(s32 id, Cam *cam) {
    V3 d, e, f;
    s32 type;
    u8 front, right, left, back, up;
    s8 v0, v1, v2, v3, v4, v5, v6, v7, v8, v9, v10, v11, v12;
    Set *p;
    s32 t;
    Cam *q;

    front = 0;
    right = 0;
    left = 0;
    p = D_800D8F50[id];
    v0 = p->b[0] + 1;
    v1 = p->b[1] + 1;
    v2 = p->b[2] + 1;
    v3 = p->b[3] + 1;
    v4 = p->b[4];
    q = D_800DE5D0[id]->cam;
    type = D_800DE5D0[id]->type;
    v5 = p->b[5] + 1;
    v6 = p->b[6] - 1;
    v7 = p->b[7] + 2;
    v8 = p->b[8] - 3;
    v9 = p->b[9];
    v10 = p->b[10];
    v11 = p->b[11];
    v12 = p->b[12] - 2;
    e.x = cam->pos.x - q->pos.x;
    e.y = cam->pos.y - q->pos.y;
    e.z = cam->pos.z - q->pos.z;
    f = e;
    math_rotate_vector_inverse(&e, &e, D_800DE5D0[id]->mtx);
    math_get_matrix_z_axis(&d, cam->mtx);
    back = 0;
    d.x = -d.x;
    d.y = -d.y;
    d.z = -d.z;
    math_rotate_vector_inverse(&d, &d, D_800DE5D0[id]->mtx);
    up = 0;
    if (d.x > 0 && (d.z >= 0 ? d.z < d.x : -d.z < d.x) ) front = 1;
    else if (d.x < 0 && (ABS(d.x) > ABS(d.z)) ) back = 1;
    else if (d.z > 0) right = 1;
    else left = 1;
    if (math_mul_fixed(d.y, d.y) > math_mul_fixed(d.x, d.x) + math_mul_fixed(d.z, d.z) && d.y < 0) up = 1;
    if (front) {
        v10 += 1;
        v8 += 2;
        v7 += 1;
        v11 += 2;
        v6 += 1;
        v9 += 1;
    } else if (back) {
        v2 -= 1;
        v3 -= 1;
    }
    if (d.y < 0) {
        if (right) {
            v2 -= 2;
            v0 -= 2;
        } else if (left) {
            v3 -= 2;
            v1 -= 2;
        }
    }
    if (e.y < 0) v8 = p->b[8] + 3;
    if (up || (!front && e.y < 0)) v4 += 2;
    if (d.x < 0 && type == 8) {
        v8 -= 2;
        v10 -= 1;
    }
    if (math_dot_product(&f, &D_800DE5D0[id]->up) < 0) {
        v0 += 0x40;
        v1 += 0x40;
        v2 += 0x40;
        v3 += 0x40;
        v4 += 0x40;
        v5 += 0x40;
        v6 += 0x40;
        v7 += 0x40;
        v8 += 0x40;
        v9 += 0x40;
        v10 += 0x40;
        v11 += 0x40;
        v12 += 0x40;
        if (type == 8) {
            v8 -= 2;
            v10 -= 1;
        }
    }
    if (id < race_get_view_count()) {
        if (cam_get_view_kind(id) == 3) {
            v4 = p->b[4] + 0x46;
            v5 = p->b[5] + 0x47;
        } else if (cam_get_view_kind(id) == 2) {
            v4 = -1;
            v5 = -1;
        }
    }
    gfx_set_part_draw_order(p->o[0], v0);
    gfx_set_part_draw_order(p->o[1], v1);
    gfx_set_part_draw_order(p->o[2], v2);
    gfx_set_part_draw_order(p->o[3], v3);
    gfx_set_part_draw_order(p->o[4], v4);
    gfx_set_part_draw_order(p->o[5], v5);
    gfx_set_part_draw_order(p->o[6], v6);
    gfx_set_part_draw_order(p->o[7], v7);
    gfx_set_part_draw_order(p->o[8], v8);
    gfx_set_part_draw_order(p->o[9], v9);
    gfx_set_part_draw_order(p->o[10], v10);
    gfx_set_part_draw_order(p->o[11], v11);
    gfx_set_part_draw_order(p->o[12], v12);
}
