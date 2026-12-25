/* ai_compute_axle_velocities - Works out how fast the front and the rear of a rival car are moving over the ground, adding the car's turning to its forward motion. */
typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[9]; V t; } M;
typedef struct { u8 p0[0x1D8]; s32 k; u8 p1[0x3C4 - 0x1DC]; V o, p3D0, d, q[8]; u8 p2[0x6F0 - 0x448]; M *m; } Car;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);

static inline void neg(V *a, V *b) { a->x = -b->x; a->z = -b->z; a->y = -b->y; }
static inline void add(V *a, V *b) { a->x += b->x; a->y += b->y; a->z += b->z; }

void ai_compute_axle_velocities(void) {
    Car *c = D_800DB1CC;
    M *m = c->m;
    V *d = &c->d;
    V *p;
    s32 a, b, t;

    a = math_mul_fixed(d->z, D_800DB1CC->k);
    b = math_mul_fixed(d->y, D_800DB1CC->k);
    t = math_mul_fixed(m->m[1], a);
    c->q[0].x = t - math_mul_fixed(m->m[2], b);
    p = c->q;
    t = math_mul_fixed(m->m[4], a);
    p->y = t - math_mul_fixed(m->m[5], b);
    t = math_mul_fixed(m->m[7], a);
    p->z = t - math_mul_fixed(m->m[8], b);
    p = c->q;
    { V *o; p[2].x = -p->x; p[2].y = -p->y; p[2].z = -p->z; o = &c->o; p->x += o->x; p->y += o->y; p->z += o->z; p[2].x += o->x; p[2].y += o->y; p[2].z += o->z; } 
    c->q[1] = c->q[0];
    c->q[3] = c->q[2];
    c->q[4] = c->q[0];
    c->q[5] = c->q[0];
    c->q[6] = c->q[2];
    c->q[7] = c->q[2];
}
