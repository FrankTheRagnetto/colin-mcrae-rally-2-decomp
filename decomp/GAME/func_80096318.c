/* car_dent_body_flat - Dents the bodywork after hitting something flat such as a wall: points near the contact are pushed in and the area around them is crumpled. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r[3]; } Mat;
typedef struct { s32 m[3][3]; Vec t; } Frame;
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
typedef struct {
    u8 p0[0xABA];
    s8 fABA;
} Car;
typedef struct { s16 x, y, z, dz, dx, dy; } P12;
typedef struct { u8 p[9]; s8 x, y, z; u8 q[4]; } P16;
typedef struct { s32 f0, f4; P12 *v; } Mesh;
typedef struct { Mesh *m[30]; P16 *p[30]; u8 pad[0x420 - 0xF0]; s32 n[15]; s32 cnt; u8 q[0x24]; } Obj;
typedef struct { Vec pos; Vec dir; u8 p18[0x18]; Car *car; s32 r, w, k; } Hit;
extern Obj *D_800D6F60;
extern Hit D_800DB5F4;
extern Vec D_800DB64C[];
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_dot_product(Vec *, Vec *);
s32 func_8003E284(s32);
void car_move_body_point(Vec *, s32, s32, Obj *);
#define ABS(x) ((x) < 0 ? -(x) : (x))

void car_dent_body_flat(void) {
    Vec d;
    Vec a;
    Vec b;
    Vec c;
    Vec o;
    s32 i, j, t, k;
    s32 lo, hi;
    s32 r2, inv, inv2, R2, amp;
    u8 side;
    Obj *obj;

    obj = &D_800D6F60[D_800DB5F4.car->fABA];
    math_scale_vector(&d, &D_800DB5F4.pos, -0x10000);
    lo = 0;
    hi = 0;
    side = math_dot_product(&D_800DB5F4.dir, &d) >= 0;
    for (i = 0; i < 12; i++) {
        d.x = D_800DB64C[i].x - D_800DB5F4.pos.x;
        d.y = D_800DB64C[i].y - D_800DB5F4.pos.y;
        d.z = D_800DB64C[i].z - D_800DB5F4.pos.z;
        t = math_dot_product(&D_800DB5F4.dir, &d);
        if (!side) t = -t;
        if (t < hi) hi = t;
        if (t > 0 && (lo == 0 || t < lo)) lo = t;
    }
    if (!side) {
        hi = -hi;
        lo = -lo;
    }
    if (hi != 0) {
        math_scale_vector(&d, &D_800DB5F4.dir, hi);
        D_800DB5F4.pos.x += d.x;
        D_800DB5F4.pos.y += d.y;
        D_800DB5F4.pos.z += d.z;
    } else if (lo != 0) {
        math_scale_vector(&d, &D_800DB5F4.dir, lo);
        D_800DB5F4.pos.x += d.x;
        D_800DB5F4.pos.y += d.y;
        D_800DB5F4.pos.z += d.z;
    }
    side = math_dot_product(&D_800DB5F4.dir, &D_800DB5F4.pos) >= 0;
    r2 = math_mul_fixed(D_800DB5F4.r, D_800DB5F4.r);
    inv = math_reciprocal_fixed(D_800DB5F4.r);
    R2 = math_mul_fixed(D_800DB5F4.w + D_800DB5F4.r, D_800DB5F4.w + D_800DB5F4.r);
    inv2 = math_reciprocal_fixed(D_800DB5F4.w);
    amp = math_mul_fixed(D_800DB5F4.k, 0x3333);
    for (i = 0; i < obj->cnt; i++) {
        for (j = 0; j < obj->n[i]; j++) {
            a.x = obj->m[i]->v[j].x << 11;
            a.y = obj->m[i]->v[j].y << 11;
            a.z = obj->m[i]->v[j].z << 11;
            b.x = D_800DB5F4.pos.x - a.x;
            b.y = D_800DB5F4.pos.y - a.y;
            b.z = D_800DB5F4.pos.z - a.z;
            t = math_dot_product(&b, &D_800DB5F4.dir);
            t = math_mul_fixed(t, t);
            if (t <= R2) {
                o = a;
                if (t <= r2) {
                    math_scale_vector(&b, &D_800DB5F4.dir, D_800DB5F4.r - math_mul_fixed(inv, t));
                    if (side) {
                        a.x -= b.x;
                        a.y -= b.y;
                        a.z -= b.z;
                    } else {
                        a.x += b.x;
                        a.y += b.y;
                        a.z += b.z;
                    }
                } else {
                    t = func_8003E284(t) * 4;
                    t = math_mul_fixed(math_mul_fixed(t - D_800DB5F4.r, inv2), amp);
                    k = b.x + b.z;
                    k = ABS(k);
                    k >>= 7;
                    k <<= 7;
                    k %= 1024;
                    k <<= 6;
                    if (k <= 0x7FFF) k -= 0x10000;
                    t = math_mul_fixed(t, k);
                    c.x = obj->p[i][j].x << 9;
                    c.y = obj->p[i][j].y << 9;
                    c.z = obj->p[i][j].z << 9;
                    math_scale_vector(&b, &c, t);
                    a.x += b.x;
                    a.y += b.y;
                    a.z += b.z;
                }
                car_move_body_point(&a, i, j, obj);
                c.x = obj->m[i]->v[j].dx << 4;
                c.y = obj->m[i]->v[j].dy << 4;
                c.z = obj->m[i]->v[j].dz << 4;
                d.x = a.x - o.x;
                d.y = a.y - o.y;
                d.z = a.z - o.z;
                math_scale_vector(&d, &d, 0x30000);
                c.x += d.x;
                c.y += d.y;
                c.z += d.z;
                obj->m[i]->v[j].dx = c.x / 16;
                obj->m[i]->v[j].dy = c.y / 16;
                obj->m[i]->v[j].dz = c.z / 16;
            }
        }
    }
}
