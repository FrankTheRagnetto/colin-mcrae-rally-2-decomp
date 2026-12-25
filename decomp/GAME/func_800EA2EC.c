/* ai_move_rival_car - Adds up the forces on a rival car, takes off air drag, and moves and turns the car by one step. */
typedef signed char s8; typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[3][3]; V t; } M34;
typedef struct {
    u8 pad0[0x1B0]; u16 x1B0; u8 pad1B2[0x32]; V x1E4[4]; u8 pad214[0x30]; V x244[4]; u8 pad274[0x30];
    V pos; u8 pad2B0[0x6C]; V r[3]; u8 pad340[0x78]; V inv; V vel; V oldVel; V ang; u8 pad3E8[0x60];
    V x448; u8 pad454[0x12C]; V x580; V x58C; u8 pad598[0x6C]; V f[4]; u8 pad634[0x30]; V x664;
    u8 pad670[0x80]; M34 *m; u8 pad6F4[0x1C]; s32 x710, x714; u8 pad718[0x14]; s32 speed;
    u8 pad730[0x3A4]; s8 xAD4; u8 padAD5[0x1C]; u8 xAF1;
} Car;
typedef struct { u8 pad0[0x408]; s32 x408; } Phys;
extern s32 D_800D6EBC;
extern s32 D_800D6EC0;
extern Car *D_800DB1CC;
extern Phys *D_800DB1D0;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector_inverse(V *, V *, M34 *);
void math_cross_product(V *, V *, V *);
void math_scale_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
void car_update_body_corners(Car *);

static inline void sub(V *o, V *p, V *q) { o->x = p->x - q->x; o->y = p->y - q->y; o->z = p->z - q->z; }
static inline V *pt(Car *c, s32 i) { return (V *)(i * 12 + (u32)c + 0x244); }
static inline V *ax(Car *c, s32 i) { return (V *)(i * 12 + (u32)c + 0x31C); }
static inline void add(V *o, V *p) { o->x += p->x; o->y += p->y; o->z += p->z; }

static inline void spin(V *q, V *d) { V s; s32 i; for (i = 0; i < 3; i++, q++) { math_cross_product(&s, d, q); q->x += s.x; q->y += s.y; q->z += s.z; } }
static inline void spin2(V *q, V *d) { V s; s32 i; for (i = 0; i < 3; i++) { math_cross_product(&s, d, &q[i]); q[i].x += s.x; q[i].y += s.y; q[i].z += s.z; } }

void ai_move_rival_car(void) {
    V F, c, T, dp, u, acc, t, r, dr, s;
    s32 i, v;
    u8 flat;

    flat = D_800DB1CC->ang.x == 0 && D_800DB1CC->ang.z == 0;
    F = D_800DB1CC->x664;
    T.x = 0;
    T.y = 0;
    T.z = 0;
    if (flat) {
        for (i = 3; i >= 0; i -= 2) {
            t = D_800DB1CC->f[i];
            F.x += t.x;
            F.y += t.y;
            F.z += t.z;
            F.x += t.x;
            F.y += t.y;
            F.z += t.z;
            T.y = math_mul_fixed(math_dot_product(&D_800DB1CC->f[i], &D_800DB1CC->r[2]), D_800DB1CC->x1E4[i].x) * 2 + T.y;
        }
    } else {
        for (i = 3; i >= 0; i--) {
            t = D_800DB1CC->f[i];
            F.x += t.x;
            F.y += t.y;
            F.z += t.z;
            r.x = pt(D_800DB1CC, i)->x - D_800DB1CC->pos.x;
            r.y = pt(D_800DB1CC, i)->y - D_800DB1CC->pos.y;
            r.z = pt(D_800DB1CC, i)->z - D_800DB1CC->pos.z;
            math_cross_product(&c, &t, &r);
            T.x += c.x;
            T.y += c.y;
            T.z += c.z;
        }
        math_rotate_vector_inverse(&t, &T, D_800DB1CC->m);
        T = t;
    }
    T.y = math_mul_fixed(T.y, 0xB333);
    math_scale_vector(&F, &F, 0xD999);
    math_scale_vector(&t, &D_800DB1CC->vel, math_mul_fixed(ABS(D_800DB1CC->speed), D_800D6EBC + D_800DB1D0->x408));
    F.x -= t.x;
    F.y -= t.y;
    F.z -= t.z;
    math_scale_vector(&acc, &F, D_800DB1CC->x714);
    acc.x += D_800DB1CC->x580.x;
    acc.y += D_800DB1CC->x580.y;
    acc.z += D_800DB1CC->x580.z;
    math_scale_vector(&acc, &acc, 0x3333);
    D_800DB1CC->oldVel = D_800DB1CC->vel;
    math_scale_vector(&acc, &acc, D_800D6EC0);
    D_800DB1CC->vel.x += acc.x;
    D_800DB1CC->vel.y += acc.y;
    D_800DB1CC->vel.z += acc.z;
    D_800DB1CC->speed = math_vector_length(&D_800DB1CC->vel);
    math_scale_vector(&dp, &D_800DB1CC->vel, D_800D6EC0);
    math_scale_vector(&acc, &acc, D_800D6EC0 / 2);
    dp.x -= acc.x;
    dp.y -= acc.y;
    dp.z -= acc.z;
    if (flat) {
        u.y = -math_mul_fixed(T.y, D_800DB1CC->inv.y);
        u.y -= math_mul_fixed(D_800DB1CC->x58C.y, math_mul_fixed(D_800DB1CC->inv.y, D_800DB1CC->x710));
        u.y = math_mul_fixed(u.y, D_800D6EC0);
        D_800DB1CC->ang.y += u.y;
        dr.y = math_mul_fixed(D_800DB1CC->ang.y, D_800D6EC0);
        u.y = math_mul_fixed(u.y, D_800D6EC0 / 2);
        dr.y -= u.y;
    } else {
        u.x = -math_mul_fixed(T.x, D_800DB1CC->inv.x);
        u.y = -math_mul_fixed(T.y, D_800DB1CC->inv.y);
        u.z = -math_mul_fixed(T.z, D_800DB1CC->inv.z);
        u.x -= math_mul_fixed(D_800DB1CC->x58C.x, math_mul_fixed(D_800DB1CC->inv.x, D_800DB1CC->x710));
        u.y -= math_mul_fixed(D_800DB1CC->x58C.y, math_mul_fixed(D_800DB1CC->inv.y, D_800DB1CC->x710));
        u.z -= math_mul_fixed(D_800DB1CC->x58C.z, math_mul_fixed(D_800DB1CC->inv.z, D_800DB1CC->x710));
        math_scale_vector(&u, &u, D_800D6EC0);
        D_800DB1CC->ang.x += u.x;
        D_800DB1CC->ang.y += u.y;
        D_800DB1CC->ang.z += u.z;
        math_scale_vector(&dr, &D_800DB1CC->ang, D_800D6EC0);
        math_scale_vector(&u, &u, D_800D6EC0 / 2);
        dr.x -= u.x;
        dr.y -= u.y;
        dr.z -= u.z;
    }
    if (D_800DB1CC->xAD4 > 0) {
        v = math_dot_product(&D_800DB1CC->r[1], &D_800DB1CC->x448);
        if (ABS(dr.x) < 6 && ABS(v) > 0xCCCC) dr.x = 0;
        if ((D_800DB1CC->x1B0 == 0 || ABS(D_800DB1CC->speed) < 0x28F) && ABS(dr.y) < 6) dr.y = 0;
        if (ABS(dr.z) < 6) dr.z = 0;
        if (D_800DB1CC->speed < 0xCCC) {
            dp.x = 0;
            dp.y = 0;
            dp.z = 0;
        }
    }
    if (flat) {
        dr.x = 0;
        dr.z = 0;
    }
    D_800DB1CC->pos.x += dp.x;
    D_800DB1CC->pos.y += dp.y;
    D_800DB1CC->pos.z += dp.z;
    D_800DB1CC->xAF1 = 0;
    if (dr.x != 0 || dr.y != 0 || dr.z != 0) {
        if (flat) {
            for (i = 0; i < 3; i += 2) {
                t.x = math_mul_fixed(dr.y, D_800DB1CC->r[i].z);
                t.y = 0;
                t.z = -math_mul_fixed(dr.y, D_800DB1CC->r[i].x);
                ax(D_800DB1CC, i)->x += t.x;
                ax(D_800DB1CC, i)->y += t.y;
                ax(D_800DB1CC, i)->z += t.z;
            }
        } else {
            V *q = D_800DB1CC->r; for (i = 0; i < 3; i++) { math_cross_product(&s, &dr, &q[i]); q[i].x += s.x; q[i].y += s.y; q[i].z += s.z; }
        }
    } else if (D_800DB1CC->speed < 0x51E) {
        D_800DB1CC->xAF1 = 1;
    }
    D_800DB1CC->m->m[0][0] = D_800DB1CC->r[0].x;
    D_800DB1CC->m->m[1][0] = D_800DB1CC->r[0].y;
    D_800DB1CC->m->m[2][0] = D_800DB1CC->r[0].z;
    D_800DB1CC->m->m[0][1] = D_800DB1CC->r[1].x;
    D_800DB1CC->m->m[1][1] = D_800DB1CC->r[1].y;
    D_800DB1CC->m->m[2][1] = D_800DB1CC->r[1].z;
    D_800DB1CC->m->m[0][2] = D_800DB1CC->r[2].x;
    D_800DB1CC->m->m[1][2] = D_800DB1CC->r[2].y;
    D_800DB1CC->m->m[2][2] = D_800DB1CC->r[2].z;
    D_800DB1CC->m->t.x = D_800DB1CC->pos.x;
    D_800DB1CC->m->t.y = D_800DB1CC->pos.y;
    D_800DB1CC->m->t.z = D_800DB1CC->pos.z;
    car_update_body_corners(D_800DB1CC);
}
