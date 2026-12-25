/* gfx_prepare_car_shading - Prepares the shading of the car model just loaded for the set-up screens: some pieces get flat shading worked out from their triangles, the others the finer shading stored in the file. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z, nz, nx, ny; } Vtx;
typedef struct { s16 x, y, z; s8 n[6]; } Vtx8;
typedef struct { s32 p0, p4; u32 a : 10; u32 b : 10; u32 c : 10; u32 d : 2; } Tri;
typedef struct { u16 first, n; Tri *tri; Vtx *v; } Mesh;
typedef struct { u8 pad[0x18]; Mesh m; } Model;
typedef struct Node { s32 p0; struct Node *next; s32 p8, pC; Model *model; u8 lod; u8 pad15[0x9F]; u8 off; } Node;
typedef struct { s32 p0, p4; Node *head; } List;
extern V3 D_80078EE0[3];
extern V3 D_80078F10, D_80078F20;
s32 gfx_count_model_points(Mesh *);
s32 math_vector_length(V3 *);
void math_divide_vector(V3 *, V3 *, s32);
void math_cross_product(V3 *, V3 *, V3 *);
#define SUB(o, a, b) (o).x = (a).x - (b).x; (o).y = (a).y - (b).y; (o).z = (a).z - (b).z

static __inline__ void sub(V3 *o, V3 *a, V3 *b) {
    o->x = a->x - b->x; o->y = a->y - b->y; o->z = a->z - b->z;
}

void gfx_prepare_car_shading(List *l) {
    Vtx *vp[3];
    V3 n;
    s8 c[3];
    Node *e;
    Mesh *m;
    Tri *t, *last;
    s32 i, k;
    V3 *p;
    Vtx8 *q;

    last = 0;
    if (l == 0) return;
    for (e = l->head; e != 0; e = e->next) {
        if (e->model != 0 && e->off == 0 && e->model->m.tri != last) {
            m = &e->model->m;
            if (e->lod < 5) {
                for (i = 0; i < m->n; i++) {
                    t = &m->tri[m->first + i];
                    vp[0] = &m->v[t->a / 3u];
                    vp[1] = &m->v[t->b / 3u];
                    vp[2] = &m->v[t->c / 3u];
                    for (k = 0; k < 3; k++) {
                        D_80078EE0[k].x = vp[k]->x << 11;
                        D_80078EE0[k].y = vp[k]->y << 11;
                        D_80078EE0[k].z = vp[k]->z << 11;
                    }
sub(&D_80078F10, &D_80078EE0[1], D_80078EE0);
 { V3 *q = &D_80078EE0[2]; V3 *r = &D_80078F20; V3 *o = D_80078EE0;
 D_80078F20.x = D_80078EE0[2].x - D_80078EE0->x;
   
 r->y = q->y - o->y; r->z = q->z - o->z; }
                    math_divide_vector(&D_80078F10, &D_80078F10, math_vector_length(&D_80078F10));
                    math_divide_vector(&D_80078F20, &D_80078F20, math_vector_length(&D_80078F20));
                    math_cross_product(&n, &D_80078F10, &D_80078F20);
                    math_divide_vector(&n, &n, math_vector_length(&n));
                    for (k = 0; k < 3; k++) {
                        vp[k]->nx = n.x / 16;
                        vp[k]->ny = n.y / 16;
                        vp[k]->nz = n.z / 16;
                    }
                }
            } else {
                for (i = 0; i < gfx_count_model_points(m); i++) {
                    q = &((Vtx8 *)m->v)[i];
                    c[0] = q->n[0];
                    c[1] = q->n[1];
                    c[2] = q->n[2];
                    n.x = c[0] << 9;
                    n.y = c[1] << 9;
                    n.z = c[2] << 9;
                    m->v[i].nx = n.x / 16;
                    m->v[i].ny = n.y / 16;
                    m->v[i].nz = n.z / 16;
                }
            }
            last = m->tri;
        }
    }
}
