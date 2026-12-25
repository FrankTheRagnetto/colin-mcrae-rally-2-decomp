/* car_prepare_part_shading - Prepares one piece of a car model for lighting: works out which way the surface of each wheel faces, or unpacks the ready-made directions for the other parts; the big-wheels cheat also makes the wheels 2.5 times larger. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s8 x, y, z; } N8;
typedef struct { s16 x, y, z; union { struct { s16 nz, nx, ny; } s; N8 b; } u; } Vtx;
typedef struct { s32 pad[2]; u32 v; } Tri;
typedef struct { u16 nq; u16 nt; Tri *t; Vtx *v; } Geo;
typedef struct { u8 pad0[0x18]; Geo geo; } Part;
typedef struct { u8 pad0[0x10]; Part *part; u8 slot; u8 pad15[0x9F]; u8 xB4; } Arg;
extern V D_800DB594[3];
extern V D_800DB5C4;
extern V D_800DB5D4;
s32 race_is_cheat_on();
s32 gfx_count_model_points(Geo *);
s32 math_vector_length(V *);
void math_cross_product(V *, V *, V *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);

#define SUB(d, a, b) { V *d_ = (d); V *a_ = (a);  d_->x = a_->x - (b)->x; d_->y = a_->y - (b)->y; d_->z = a_->z - (b)->z; }

void car_prepare_part_shading(Arg *arg0) {
    Vtx *p[3];
    V n;
    N8 c;
    s32 i, j;
    Geo *g;
    Tri *t;

    if (arg0 != 0 && arg0->part != 0 && arg0->xB4 == 0) {
        g = &arg0->part->geo;
        if (arg0->slot < 5) {
            for (i = 0; i < g->nt; i++) {
                t = g->t; t += g->nq + i;
                p[0] = &g->v[(t->v & 0x3FF) / 3];
                p[1] = &g->v[((t->v >> 10) & 0x3FF) / 3];
                p[2] = &g->v[((t->v >> 20) & 0x3FF) / 3];
                for (j = 0; j < 3; j++) {
                    D_800DB594[j].x = p[j]->x << 11;
                    D_800DB594[j].y = p[j]->y << 11;
                    D_800DB594[j].z = p[j]->z << 11;
                }
                SUB(&D_800DB5C4, &D_800DB594[1], &D_800DB594[0]);
                SUB(&D_800DB5D4, &D_800DB594[2], &D_800DB594[0]);
                math_divide_vector(&D_800DB5C4, &D_800DB5C4, math_vector_length(&D_800DB5C4));
                math_divide_vector(&D_800DB5D4, &D_800DB5D4, math_vector_length(&D_800DB5D4));
                math_cross_product(&n, &D_800DB5C4, &D_800DB5D4);
                math_divide_vector(&n, &n, math_vector_length(&n));
                for (j = 0; j < 3; j++) {
                    p[j]->u.s.nx = n.x / 16;
                    p[j]->u.s.ny = n.y / 16;
                    p[j]->u.s.nz = n.z / 16;
                }
            }
            if (race_is_cheat_on(6) & 0xFF) {
                for (i = 0; i < gfx_count_model_points(g); i++) {
                    D_800DB5C4.x = g->v[i].x << 11;
                    D_800DB5C4.y = g->v[i].y << 11;
                    D_800DB5C4.z = g->v[i].z << 11;
                    math_scale_vector(&D_800DB5C4, &D_800DB5C4, 0x28000);
                    g->v[i].x = D_800DB5C4.x >> 11;
                    g->v[i].y = D_800DB5C4.y >> 11;
                    g->v[i].z = D_800DB5C4.z >> 11;
                }
            }
        } else {
            for (i = 0; i < gfx_count_model_points(g); i++) {
                Vtx *q = &g->v[i];
                c.x = q->u.b.x;
                c.y = q->u.b.y;
                c.z = q->u.b.z;
                n.x = c.x << 9;
                n.y = c.y << 9;
                n.z = c.z << 9;
                g->v[i].u.s.nx = n.x / 16;
                g->v[i].u.s.ny = n.y / 16;
                g->v[i].u.s.nz = n.z / 16;
            }
        }
    }
}
