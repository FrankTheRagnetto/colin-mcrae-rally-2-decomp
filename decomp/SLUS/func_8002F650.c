/* gfx_draw_glows - Draws every glowing lamp for one view: car lamps, starting lights and cheat shots, brighter when they face the camera, with their light and reflection on the ground. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { s32 x, y, z; } V;
typedef struct Node { u8 pad0[0xC]; struct Node *parent; u8 pad10[0x68]; s32 m[12]; u8 padA8[0xD]; u8 mask; } Node;
typedef struct {
    s32 type; V pos, dir; V f1C, f28; s32 f34, f38, f3C, f40, f44, f48, f4C; u8 on, f51; Node *node;
} Light;
typedef struct { V pos; s32 xC, x10, x14, x18; u8 r, g, b, a; } Quad;
extern s32 D_80049DDC;
extern V D_80049DE0[3];
extern Light *D_80057E78;
extern Quad D_80057E88;
s32 math_mul_fixed(s32, s32);
s16 math_arccosine(s32);
void math_rotate_vector(V *, V *, s32 *);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
void gfx_queue_sprite(Quad *, s32);
void math_get_matrix_position(V *, s32 *);
void math_get_matrix_z_axis(V *, s32 *);
void gfx_draw_glow_reflection(Light *, V *);
void gfx_draw_glow_on_ground(Light *, V *, V *, V *);

static inline void side(V *o, V *p) { o->x = -p->z; o->y = 0; o->z = p->x; }
static inline void quad(Quad *q, s32 k, s32 w, s32 h) {
    q->r = k >> 16; q->g = k >> 16; q->b = k >> 16; q->a = 1;
    q->xC = -w; q->x10 = h; q->x14 = w; q->x18 = -h;
}

void gfx_draw_glows(Node *arg0, s32 arg1) {
    V dir, pos, t, u, w;
    s32 i, k, d, ang, m;
    u8 bit;
    Light *o;

    bit = 1 << arg1;
    math_get_matrix_z_axis(&D_80049DE0[0], arg0->m);
    D_80049DE0[0].y = 0;
    math_divide_vector(&D_80049DE0[0], &D_80049DE0[0], math_vector_length(&D_80049DE0[0]));
    side(&D_80049DE0[2], &D_80049DE0[0]);
    for (i = 0; i < D_80049DDC; i++) {
        o = &D_80057E78[i];
        if (o->type != 0 && o->on != 0 && o->f3C > 0
            && (o->node == 0 || ((o->node->mask & bit) && (o->node->parent == 0 || (o->node->parent->mask & bit))))) {
            k = 0;
            if (o->node == 0) {
                dir = o->dir;
                pos = o->pos;
            } else {
                math_rotate_vector(&dir, &o->dir, o->node->m);
                math_rotate_vector(&pos, &o->pos, o->node->m);
                math_get_matrix_position(&u, o->node->m);
                pos.x += u.x;
                pos.y += u.y;
                pos.z += u.z;
            }
            if ((u32)(o->type - 2) < 2) {
                math_get_matrix_position(&t, arg0->m);
                t.x = pos.x - t.x;
                t.y = pos.y - t.y;
                t.z = pos.z - t.z;
                if (ABS(t.x) > ABS(t.y) && ABS(t.x) > ABS(t.z)) m = t.x;
                else if (ABS(t.y) > ABS(t.x) && ABS(t.y) > ABS(t.z)) m = t.y;
                else m = t.z;
                m = ABS(m);
                if (m != 0) math_divide_vector(&t, &t, m);
                if (t.x == 0 && t.y == 0 && t.z == 0) t.x = 0x10000;
                math_divide_vector(&t, &t, math_vector_length(&t));
                d = math_dot_product(&t, &dir);
                if (ABS(d) > 0xFD6F) { ang = 0xB40000; if (d > 0) ang = 0; } else { ang = math_arccosine(d) * 0x1680; }
                if (ang > 0x5A0000) { ang -= 0x5A0000; k = math_mul_fixed(ang, 0x3D7); } else if (ang < 0x5A0000 && o->type == 3) { ang = 0x5A0000 - ang; k = math_mul_fixed(ang, 0x3D7); }
                if (k > 0x10000) k = 0x10000;
            } else {
                k = 0x10000;
            }
            if (k > 0) {
                k = math_mul_fixed(k, o->f3C) * 0xFE; quad(&D_80057E88, k, o->f34, o->f38);
                D_80057E88.pos = pos;
                gfx_queue_sprite(&D_80057E88, o->f48);
                if (o->f44 != 0) gfx_draw_glow_reflection(o, &w);
            }
            if (o->f51 != 0) gfx_draw_glow_on_ground(o, &pos, &w, &dir);
        }
    }
    
}
