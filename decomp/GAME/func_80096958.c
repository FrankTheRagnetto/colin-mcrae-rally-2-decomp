/* car_dent_body_round - Dents the bodywork after hitting something narrow such as a post or a corner: points around an upright line are pushed in and the edge is crumpled. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s16 x, y, z, nz, nx, ny; } Vtx;
typedef struct { u8 p0[8]; Vtx *v; } Mesh;
typedef struct { u8 p0[9]; s8 x, y, z; u8 pC[4]; } Nrm;
typedef struct {
    Mesh *m[30];
    Nrm *n[30];
    u8 pF0[0x420 - 0xF0];
    s32 cnt[15];
    s32 num;
    u8 p460[0x24];
} Obj;
typedef struct { u8 p0[0xABA]; s8 model; } Car;
typedef struct {
    Vec pos;
    Vec dir;
    Vec axis;
    s32 r;
    s32 p28, p2C;
    Car *car;
    s32 dt;
    s32 w;
    s32 k;
} Hit;
extern Obj *D_800D6F60;
extern Hit D_800DB5F4;
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
s32 func_8003E284(s32);
void car_move_body_point(Vec *, s32, s32, Obj *);
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
#define ADD(o, a, b) SET(o, (a)->x + (b)->x, (a)->y + (b)->y, (a)->z + (b)->z)
#define SUB(o, a, b) SET(o, (a)->x - (b)->x, (a)->y - (b)->y, (a)->z - (b)->z)

static __inline__ void Add(Vec *o, Vec *a, Vec *b) { ADD(o, a, b); }
void car_dent_body_round(void) {
    Vec t;
    Vec v;
    Vec d;
    Vec n;
    Vec old;
    s32 r2, ri, wi, max, k;
    Obj *o;
    s32 i, j;
    s32 dist, s;

    o = &D_800D6F60[D_800DB5F4.car->model];
    if (math_dot_product(&D_800DB5F4.pos, &D_800DB5F4.dir) >= 0) {
        math_scale_vector(&D_800DB5F4.dir, &D_800DB5F4.dir, -0x10000);
    }
    math_scale_vector(&t, &D_800DB5F4.dir, D_800DB5F4.dt);
    ADD(&D_800DB5F4.pos, &D_800DB5F4.pos, &t);
    r2 = math_mul_fixed(D_800DB5F4.r, D_800DB5F4.r);
    ri = math_reciprocal_fixed(D_800DB5F4.r);
    max = math_mul_fixed(D_800DB5F4.w + D_800DB5F4.r, D_800DB5F4.w + D_800DB5F4.r);
    wi = math_reciprocal_fixed(D_800DB5F4.w);
    k = math_mul_fixed(D_800DB5F4.k, 0x3333);
    for (i = 0; i < o->num; i++) {
        for (j = 0; j < o->cnt[i]; j++) {
            SET(&v, o->m[i]->v[j].x << 11, o->m[i]->v[j].y << 11, o->m[i]->v[j].z << 11);
            SUB(&d, &D_800DB5F4.pos, &v);
            math_scale_vector(&t, &D_800DB5F4.axis, math_dot_product(&d, &D_800DB5F4.axis));
            SUB(&d, &d, &t);
            dist = math_dot_product(&d, &d);
            if (max >= dist) {
                old = v;
                if (r2 >= dist) {
                    math_scale_vector(&d, &D_800DB5F4.dir, D_800DB5F4.r - math_mul_fixed(ri, dist));
                } else {
                    dist = func_8003E284(dist) * 4;
 dist = math_mul_fixed(math_mul_fixed(dist - D_800DB5F4.r, wi), k);
                    s = d.x + d.z;
                    if (s < 0) s = -s;
                    s >>= 7; s <<= 7;
                    s %= 1024; s <<= 6;
                    if (s < 0x8000) s -= 0x10000;
                    dist = math_mul_fixed(dist, s);
                    SET(&n, o->n[i][j].x << 9, o->n[i][j].y << 9, o->n[i][j].z << 9);
                    math_scale_vector(&d, &n, dist);
                }
                ADD(&v, &v, &d); do { } while (0);
                car_move_body_point(&v, i, j, o);
                SET(&n, o->m[i]->v[j].nx << 4, o->m[i]->v[j].ny << 4, o->m[i]->v[j].nz << 4);
                SUB(&t, &v, &old);
                math_scale_vector(&t, &t, 0x30000);
                ADD(&n, &n, &t);
                o->m[i]->v[j].nx = n.x / 16;
                o->m[i]->v[j].ny = n.y / 16;
                o->m[i]->v[j].nz = n.z / 16;
            }
        }
    }
}
