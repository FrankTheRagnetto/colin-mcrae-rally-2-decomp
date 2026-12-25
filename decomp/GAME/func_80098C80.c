/* car_attach_body_shapes - Links each body part of a car to its original undamaged shape, resets the drawn part to it and measures the size of every part and of the whole body. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z, nz, nx, ny; } P12;
typedef struct { s16 x, y, z; s8 nx, ny, nz; s8 p[7]; } P16;
typedef struct { s32 f0, f4; P12 *v; } Mesh;
typedef struct { u8 pad[0x14]; u8 id; } Part;
typedef struct {
    Mesh *m[15]; Part *q[15]; P16 *p[15]; V3 mid[15]; V3 ext[15]; u8 p1[0x410 - 0x21C];
    s32 maxx, minx, maxz, minz; s32 n[15]; s32 cnt;
} Obj;
extern u8 D_800DB6E0[];
extern P16 ***D_800D6F68;
extern u8 **D_800D6F6C;
void car_save_body_shape();
void math_scale_vector(V3 *, V3 *, s32);

static inline void add(V3 *d, V3 *a, V3 *b) {
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}
static inline void sub(V3 *d, V3 *a, V3 *b) {
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

void car_attach_body_shapes(s32 arg0, s32 arg1, Obj *arg2) {
    V3 t, max, d, v, n;
    V3 *p, *q;
    s32 i, j, k, idx;
    s32 x0, x1, y0, y1, z0, z1, id;

    if (D_800DB6E0[arg0] != 0) {
        if (D_800D6F68[arg0] == 0) {
            car_save_body_shape(arg0, arg1, arg2);
        }
        for (i = 0; i < arg2->cnt; i++) {
            k = 0; idx = -1;
            for (id = arg2->q[i]->id; k <= arg2->cnt; k++) {
                if (D_800D6F6C[arg0][k] == id) {
                    idx = k;
                    k = arg2->cnt;
                }
            }
            if (idx >= 0) {
                x1 = y1 = z1 = -0x640000;
                x0 = y0 = z0 = 0x640000;
                arg2->p[i] = D_800D6F68[arg0][idx];
                for (j = 0; j < arg2->n[i]; j++) {
                    v.x = arg2->p[i][j].x << 11;
                    v.y = arg2->p[i][j].y << 11;
                    v.z = arg2->p[i][j].z << 11;
                    arg2->m[i]->v[j].x = v.x / 2048;
                    arg2->m[i]->v[j].y = v.y / 2048;
                    arg2->m[i]->v[j].z = v.z / 2048;
                    n.x = arg2->p[i][j].nx << 9;
                    n.y = arg2->p[i][j].ny << 9;
                    n.z = arg2->p[i][j].nz << 9;
                    arg2->m[i]->v[j].nx = n.x / 16;
                    arg2->m[i]->v[j].ny = n.y / 16;
                    arg2->m[i]->v[j].nz = n.z / 16;
                    t.x = arg2->m[i]->v[j].x << 11;
                    t.y = arg2->m[i]->v[j].y << 11;
                    t.z = arg2->m[i]->v[j].z << 11;
                    if (t.x > x1) x1 = t.x;
                    if (t.x < x0) x0 = t.x;
                    if (t.y > y1) y1 = t.y;
                    if (t.y < y0) y0 = t.y;
                    if (t.z > z1) z1 = t.z;
                    if (t.z < z0) z0 = t.z;
                    if (t.x >= 0) {
                        if (t.x > arg2->maxx) arg2->maxx = t.x;
                    } else {
                        if (t.x < arg2->minx) arg2->minx = t.x;
                    }
                    if (t.z >= 0) {
                        if (t.z > arg2->maxz) arg2->maxz = t.z;
                    } else {
                        if (t.z < arg2->minz) arg2->minz = t.z;
                    }
                }
max.x = x1; max.y = y1; max.z = z1;d.x = x0; d.y = y0; d.z = z0;d.x -= x1; d.y -= y1; d.z -= z1;math_scale_vector(&d, &d, 0x8000);
(arg2->mid + i)->x = max.x + d.x; (arg2->mid + i)->y = max.y + d.y; (arg2->mid + i)->z = max.z + d.z;(arg2->ext + i)->x = max.x - (arg2->mid + i)->x; (arg2->ext + i)->y = max.y - (arg2->mid + i)->y; (arg2->ext + i)->z = max.z - (arg2->mid + i)->z;            }
        }
    }
}
