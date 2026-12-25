/* car_apply_crash_between_cars - Works out the crash between two cars: they share their speed according to their weight, get pushed and spun, are dented and throw sparks. A hard knock spins them twice as much. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { s32 x, y, z; } V;
typedef struct {
    u8 pad0[0x1D8]; u8 x1D8[0xCC];
    V pos; u8 pad2B0[0x6C];
    V r, u, f; u8 pad340[0x84];
    V x3C4; u8 pad3D0[0xC];
    V x3DC; u8 pad3E8[0x198];
    V x580, x58C, x598; u8 pad5A4[0x14C];
    s32 x6F0; u8 pad6F4[0x1C];
    s32 mass; u8 pad714[0x200];
    s32 x914; u8 pad918[0x1BD];
    s8 xAD5; u8 padAD6[0x1C];
    u8 xAF2; u8 padAF3[2];
    u8 xAF5; u8 padAF6[0x23];
    u8 xB19;
} Car;
typedef struct { u8 pad0[0x2C]; V p[1]; } Hull;
extern s32 D_800D6EC4;
extern Hull *D_800DBBBC;
extern Hull *D_800DBBD8;
extern V D_800DD41C;
extern s8 D_800DE02C;
extern s8 D_800DE030;
extern s8 D_800DE040;
extern s8 D_800DE044;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void math_rotate_vector(V *, V *, s32);
void math_rotate_vector_inverse(V *, V *, s32);
void math_cross_product(V *, V *, V *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
u8 race_is_cheat_on(s32);
void gfx_spawn_impact_particles(s32, V *, Car *, V *, s32, s32);
void car_handle_impact(Car *, V *, V *, s32, s32, s32);
void car_limit_collision_spin(V *);
void car_clamp_hit_point(V *, u8 *, s32);

static inline V *pt(Hull *h, s32 i) { return (V *)(i * 12 + (u32)h + 0x2C); }
static inline V *pt2(s32 i, Hull *h) { return (V *)(i * 12 + (u32)h + 0x2C); }
static inline void sub(V *o, V *p, V *q) { o->x = p->x - q->x; o->y = p->y - q->y; o->z = p->z - q->z; }

void car_apply_crash_between_cars(Car *arg0, Car *arg1) {
    V a, b, t, w, p, q, m[3];
    u8 hit[2];
    s32 va, vb, e, k, d, n, e2, l, d2, n2, l2, j;
    V *c;
    V *h; u8 *hb;

    car_clamp_hit_point(&arg0->x598, arg0->x1D8, 0);
    car_clamp_hit_point(&arg1->x598, arg1->x1D8, 0);
    math_cross_product(&t, &arg0->x3DC, &arg0->x598);
    math_rotate_vector(&p, &t, arg0->x6F0);
    p.x += arg0->x3C4.x;
    p.y += arg0->x3C4.y;
    p.z += arg0->x3C4.z;
    math_cross_product(&t, &arg1->x3DC, &arg1->x598);
    math_rotate_vector(&q, &t, arg1->x6F0);
    q.x += arg1->x3C4.x;
    q.y += arg1->x3C4.y;
    q.z += arg1->x3C4.z;
    va = math_dot_product(&p, &D_800DD41C);
    vb = math_dot_product(&q, &D_800DD41C);
    e = math_mul_fixed(va - vb, 0);
    k = math_mul_fixed(va, arg0->mass) + math_mul_fixed(vb, arg1->mass);
    n = math_div_fixed(k - math_mul_fixed(e, arg1->mass), arg0->mass + arg1->mass);
    e2 = n + e;
    d = n - va;
    math_scale_vector(&a, &D_800DD41C, d);
    if (arg0->xB19 == 0 && ABS(d) > 0x9999 && (arg0->xAF2 == 0 || arg1->xAF2 == 0)) {
        hit[0] = 1;
        t.x = -arg0->r.y;
        t.y = -arg0->u.y;
        t.z = -arg0->f.y;
        math_scale_vector(&t, &t, 0x40000);
        arg0->x598.x += t.x;
        arg0->x598.y += t.y;
        arg0->x598.z += t.z;
    } else {
        hit[0] = 0;
    }
    d = e2 - vb;
    math_scale_vector(&b, &D_800DD41C, d);
    if (arg1->xB19 == 0 && ABS(d) > 0x9999 && (arg0->xAF2 == 0 || arg1->xAF2 == 0)) {
        hit[1] = 1;
        t.x = -arg1->r.y;
        t.y = -arg1->u.y;
        t.z = -arg1->f.y;
        math_scale_vector(&t, &t, 0x40000);
        arg1->x598.x += t.x;
        arg1->x598.y += t.y;
        arg1->x598.z += t.z;
    } else {
        hit[1] = 0;
    }
    if (arg0->xAD5 != 1 && a.y < 0) {
        b.y -= a.y;
        a.y = 0;
    }
    if (arg1->xAD5 != 1 && b.y < 0) {
        a.y -= b.y;
        b.y = 0;
    }
    math_scale_vector(&a, &a, D_800D6EC4);
    math_rotate_vector_inverse(&t, &a, arg0->x6F0);
    arg0->x580.x += a.x;
    arg0->x580.y += a.y;
    arg0->x580.z += a.z;
    math_cross_product(&w, &t, &arg0->x598);
    if (hit[0]) {
        math_scale_vector(&w, &w, 0x40000);
        arg0->xB19 = 1;
        arg0->x914 = 0x10000;
    } else {
        math_scale_vector(&w, &w, 0x20000);
    }
    arg0->x58C.x += w.x;
    arg0->x58C.y += w.y;
    arg0->x58C.z += w.z;
    car_limit_collision_spin(&arg0->x58C);
    math_scale_vector(&b, &b, D_800D6EC4);
    math_rotate_vector_inverse(&t, &b, arg1->x6F0);
    arg1->x580.x += b.x;
    arg1->x580.y += b.y;
    arg1->x580.z += b.z;
    math_cross_product(&w, &t, &arg1->x598);
    if (hit[1]) {
        math_scale_vector(&w, &w, 0x40000);
        arg1->xB19 = 1;
        arg1->x914 = 0x10000;
    } else {
        math_scale_vector(&w, &w, 0x20000);
    }
    arg1->x58C.x += w.x;
    arg1->x58C.y += w.y;
    arg1->x58C.z += w.z;
    car_limit_collision_spin(&arg1->x58C);
    if (D_800DE044 != 0) {
        car_handle_impact(arg0, &D_800DBBD8->p[D_800DE040], &D_800DD41C, 0, 0, 0);
        car_handle_impact(arg1, &D_800DBBD8->p[D_800DE040], &D_800DD41C, 0, 2, 0);
    } else if (D_800DE030 != 0) {
        car_handle_impact(arg0, &D_800DBBBC->p[D_800DE02C], &D_800DD41C, 0, 2, 0);
        car_handle_impact(arg1, &D_800DBBBC->p[D_800DE02C], &D_800DD41C, 0, 0, 0);
    }
    t.x = p.x - q.x;
    t.y = p.y - q.y;
    t.z = p.z - q.z;
    math_scale_vector(&m[0], &D_800DD41C, math_dot_product(&t, &D_800DD41C));
    m[0].x = t.x - m[0].x;
    m[0].y = t.y - m[0].y;
    m[0].z = t.z - m[0].z;
    if (race_is_cheat_on(4)) {
        arg0->x580.x -= a.x;
        arg0->x580.y -= a.y;
        arg0->x580.z -= a.z;
        arg0->x3C4.x += a.x;
        arg0->x3C4.y += a.y;
        arg0->x3C4.z += a.z;
        arg0->x3C4.x += a.x;
        arg0->x3C4.y += a.y;
        arg0->x3C4.z += a.z;
        arg1->x580.x -= b.x;
        arg1->x580.y -= b.y;
        arg1->x580.z -= b.z;
        arg1->x3C4.x += b.x;
        arg1->x3C4.y += b.y;
        arg1->x3C4.z += b.z;
        arg1->x3C4.x += b.x;
        arg1->x3C4.y += b.y;
        arg1->x3C4.z += b.z;
    }
    l = math_vector_length(&m[0]);
    if (l >= 0x3334) {
        math_divide_vector(&m[0], &m[0], -l);
        math_cross_product(&m[1], &m[0], &D_800DD41C);
        math_divide_vector(&m[1], &m[1], math_vector_length(&m[1]));
        m[2] = D_800DD41C;
        if (D_800DE044 != 0) {
            h = pt(D_800DBBD8, D_800DE040);
            a.x = h->x - arg0->pos.x;
            a.y = h->y - arg0->pos.y;
            a.z = h->z - arg0->pos.z;
            b.x = h->x - arg1->pos.x;
            b.y = h->y - arg1->pos.y;
            b.z = h->z - arg1->pos.z;
        } else if (D_800DE030 != 0) {
            h = pt(D_800DBBBC, D_800DE02C);
            a.x = h->x - arg0->pos.x;
            a.y = h->y - arg0->pos.y;
            a.z = h->z - arg0->pos.z;
            b.x = h->x - arg1->pos.x;
            b.y = h->y - arg1->pos.y;
            b.z = h->z - arg1->pos.z;
        }
        a.y = 0;
        math_scale_vector(&a, &a, 0xCCCC);
        b.y = 0;
        math_scale_vector(&b, &b, 0xCCCC);
        l = math_mul_fixed(l, 0x20000);
        if (l > 0x10000) l = 0x10000;
        if (arg0->xAF5 == 0 && arg1->xAF5 == 0) {
            gfx_spawn_impact_particles(l, &a, arg0, m, 0x90000, 0x6666);
            gfx_spawn_impact_particles(l, &b, arg1, m, 0x90000, 0x6666);
        }
    }
}
