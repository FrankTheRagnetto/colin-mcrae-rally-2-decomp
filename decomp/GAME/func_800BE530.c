/* trk_move_knocked_objects - Moves the roadside objects that cars have hit: some tip over until they lie on the ground, others fly, fall, slide to a stop and settle flat. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { s16 x, y, z; } SV;
typedef struct { s32 f0; u8 *m; s32 f8, fC; V n; V w; V v; V off; V ext; s32 h; s32 f50; u8 f54, f55, f56, f57; } O;
extern s32 D_800D6EC0;
extern u8 D_800E19D0;
extern V D_800E19DC[];
extern O D_800E1A3C[];
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(V *, V *, void *);
void math_cross_product(V *, V *, V *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
u8 race_is_cheat_on(s32);
void gfx_mark_node_changed(void *);
void math_get_matrix_position(void *, void *);
void math_get_matrix_x_axis(void *, void *);
void math_get_matrix_y_axis(void *, void *);
void math_get_matrix_z_axis(void *, void *);
void func_8002E2A8(void *, void *);
void math_set_matrix_x_axis(void *, void *);
void math_set_matrix_z_axis(void *, void *);
void math_set_matrix_y_axis(void *, void *);
void math_rotate_axes(V *, SV *);
s32 trk_settle_object_on_ground(O *, V *);

#define SET(d, a, b, c) d.x = a; d.y = b; d.z = c
#define SETP(d, a, b, c) { V *q = &d; q->x = a; q->y = b; q->z = c; }
#define ADD(d, a, b) d.x = a.x + b.x; d.y = a.y + b.y; d.z = a.z + b.z
#define SUB(d, a, b) d.x = a.x - b.x; d.y = a.y - b.y; d.z = a.z - b.z

void trk_move_knocked_objects(void) {
    V t, p;
    V m[3];
    V nn, d, g;
    SV rot;
    s32 i, k, l;
    O *o;

    for (i = 0; i < D_800E19D0; i++) {
        o = &D_800E1A3C[i];
        switch (o->f8) {
        case 1:
            math_scale_vector(&o->w, &o->w, 0x11999);
            math_get_matrix_x_axis(&m[0], o->m + 0x48);
            math_get_matrix_y_axis(&m[1], o->m + 0x48);
            math_get_matrix_z_axis(&m[2], o->m + 0x48);
            rot.x = math_mul_fixed(math_mul_fixed(o->w.x, D_800D6EC0), 0x28B);
            rot.y = math_mul_fixed(math_mul_fixed(o->w.y, D_800D6EC0), 0x28B);
            rot.z = math_mul_fixed(math_mul_fixed(o->w.z, D_800D6EC0), 0x28B);
            math_rotate_axes(m, &rot);
            k = math_dot_product(&o->n, &m[1]);
            if (k <= 0) {
                math_scale_vector(&t, &o->n, k);
                SUB(t, m[1], t);
                math_divide_vector(&m[1], &t, math_vector_length(&t));
                math_scale_vector(&t, &m[1], math_dot_product(&m[1], &m[0]));
                SUB(t, m[0], t);
                math_divide_vector(&m[0], &t, math_vector_length(&t));
                math_cross_product(&t, &m[0], &m[1]);
                math_divide_vector(&m[2], &t, math_vector_length(&t));
                o->f8 = 0;
            }
            math_set_matrix_x_axis(&m[0], o->m + 0x48);
            math_set_matrix_y_axis(&m[1], o->m + 0x48);
            math_set_matrix_z_axis(&m[2], o->m + 0x48);
            gfx_mark_node_changed(o->m);
            break;
        case 2:
            math_get_matrix_x_axis(&m[0], o->m + 0x48);
            math_get_matrix_y_axis(&m[1], o->m + 0x48);
            math_get_matrix_z_axis(&m[2], o->m + 0x48);
            math_rotate_vector(&p, &o->off, o->m + 0x48);
            math_get_matrix_position(&t, o->m + 0x48);
            ADD(p, p, t);
            SETP(D_800E19DC[0], o->ext.x, -o->ext.y, o->ext.z);
            SETP(D_800E19DC[1], o->ext.x, -o->ext.y, -o->ext.z);
            SETP(D_800E19DC[2], -o->ext.x, -o->ext.y, -o->ext.z);
            SETP(D_800E19DC[3], -o->ext.x, -o->ext.y, o->ext.z);
            SETP(D_800E19DC[4], o->ext.x, o->ext.y, o->ext.z);
            SETP(D_800E19DC[5], o->ext.x, o->ext.y, -o->ext.z);
            SETP(D_800E19DC[6], -o->ext.x, o->ext.y, -o->ext.z);
            SETP(D_800E19DC[7], -o->ext.x, o->ext.y, o->ext.z);
            rot.x = math_mul_fixed(math_mul_fixed(o->w.x, D_800D6EC0), 0x28B);
            rot.y = math_mul_fixed(math_mul_fixed(o->w.y, D_800D6EC0), 0x28B);
            rot.z = math_mul_fixed(math_mul_fixed(o->w.z, D_800D6EC0), 0x28B);
            math_rotate_axes(m, &rot);
            if (o->f56) {
                SET(g, 0, 0, 0);
            } else {
                SET(g, 0, -0xA3D, 0);
            }
            if (race_is_cheat_on(1)) {
                math_scale_vector(&g, &g, 0x8000);
            }
            math_scale_vector(&g, &g, D_800D6EC0);
            ADD(o->v, o->v, g);
            math_scale_vector(&d, &o->v, D_800D6EC0);
            math_scale_vector(&g, &g, D_800D6EC0 / 2);
            SUB(d, d, g);
            ADD(p, p, d);
            if (o->f56) {
                math_scale_vector(&o->w, &o->w, 0xCCCC);
                k = math_vector_length(&o->w);
                math_scale_vector(&o->v, &o->v, 0xCCCC);
                l = math_vector_length(&o->v);
                if (k < 0x28F && l < 0x28F) {
                    SET(o->w, 0, 0, 0);
                    SET(o->v, 0, 0, 0);
                    if (math_dot_product(&m[2], &o->n) >= 0) {
                        nn = o->n;
                    } else {
                        math_divide_vector(&nn, &o->n, 0xFFFF0000);
                    }
                    SUB(t, nn, m[2]);
                    k = math_vector_length(&t);
                    if (k >= 0x199A) {
                        math_divide_vector(&t, &t, k);
                        math_scale_vector(&t, &t, 0x1999);
                        ADD(t, m[2], t);
                        math_divide_vector(&m[2], &t, math_vector_length(&t));
                    } else {
                        m[2] = nn;
                        o->f8 = 0;
                    }
                    math_scale_vector(&t, &m[2], math_dot_product(&m[0], &m[2]));
                    SUB(t, m[0], t);
                    math_divide_vector(&m[0], &t, math_vector_length(&t));
                    math_cross_product(&t, &m[2], &m[0]);
                    math_divide_vector(&m[1], &t, math_vector_length(&t));
                }
                math_set_matrix_x_axis(&m[0], o->m + 0x48);
                math_set_matrix_y_axis(&m[1], o->m + 0x48);
                math_set_matrix_z_axis(&m[2], o->m + 0x48);
                p.y += trk_settle_object_on_ground(o, &p);
            } else {
                math_set_matrix_x_axis(&m[0], o->m + 0x48);
                math_set_matrix_y_axis(&m[1], o->m + 0x48);
                math_set_matrix_z_axis(&m[2], o->m + 0x48);
                if (o->v.y < 0) {
                    s32 h = trk_settle_object_on_ground(o, &p);
                    if (h >= -0xCCB) {
                        p.y += h;
                        o->f56 = 1;
                    }
                }
            }
            math_rotate_vector(&t, &o->off, o->m + 0x48);
            SUB(t, p, t);
            func_8002E2A8(&t, o->m + 0x48);
            gfx_mark_node_changed(o->m);
            break;
        }
    }
}
