/* car_dent_shown_body_flat - Dents the car shown in the set-up screens as if it had hit a wall: points near the hit are pushed in, and the band around them is crumpled. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z, nz, nx, ny; } P12;
typedef struct { s16 x, y, z; s8 nx, ny, nz; s8 bx, by, bz; s8 p[4]; } P16;
typedef struct { s32 f0, f4; P12 *v; } Mesh;
typedef struct { Mesh *m[30]; P16 *p[30]; u8 p0[0x24C - 0xF0]; u16 n[15]; u8 cnt; } Car;
typedef struct { u8 p[0x64]; V3 c[12]; } Shad;
typedef struct { V3 a, b, c; s32 d, e; u8 on; s32 x30, x34, x38; } S;
extern S D_8007A0E4;
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
s32 math_dot_product(V3 *, V3 *);
void math_scale_vector(V3 *, V3 *, s32);
s32 func_8003E284(s32);
void car_move_shown_body_point(V3 *, s32, s32, Car *);

void car_dent_shown_body_flat(Car *arg0, Shad *arg1) {
    V3 v, p, d, n, old;
    s32 r0, inv0, inv1, r1, k;
    s32 i, j, t, lo, hi, s;
    u8 side;

    math_scale_vector(&v, &D_8007A0E4.a, -0x10000);
    side = math_dot_product(&D_8007A0E4.b, &v) >= 0;
    hi = 0;
    lo = 0;
    for (i = 0; i < 12; i++) {
        v.x = (arg1->c + i)->x - D_8007A0E4.a.x;
        v.y = (arg1->c + i)->y - D_8007A0E4.a.y;
        v.z = (arg1->c + i)->z - D_8007A0E4.a.z;
        t = math_dot_product(&D_8007A0E4.b, &v);
        if (!side) {
            t = -t;
        }
        if (t < lo) {
            lo = t;
        }
        if (t > 0 && (hi == 0 || t < hi)) {
            hi = t;
        }
    }
    if (!side) {
        lo = -lo;
        hi = -hi;
    }
    if (lo != 0) {
        math_scale_vector(&v, &D_8007A0E4.b, lo);
        D_8007A0E4.a.x += v.x;
        D_8007A0E4.a.y += v.y;
        D_8007A0E4.a.z += v.z;
    } else if (hi != 0) {
        math_scale_vector(&v, &D_8007A0E4.b, hi);
        D_8007A0E4.a.x += v.x;
        D_8007A0E4.a.y += v.y;
        D_8007A0E4.a.z += v.z;
    }
    side = math_dot_product(&D_8007A0E4.b, &D_8007A0E4.a) >= 0;
    r0 = math_mul_fixed(D_8007A0E4.x30, D_8007A0E4.x30);
    inv0 = math_reciprocal_fixed(D_8007A0E4.x30);
    r1 = math_mul_fixed(D_8007A0E4.x34 + D_8007A0E4.x30, D_8007A0E4.x34 + D_8007A0E4.x30);
    inv1 = math_reciprocal_fixed(D_8007A0E4.x34);
    k = math_mul_fixed(D_8007A0E4.x38, 0x3333);
    for (i = 0; i < arg0->cnt; i++) {
        for (j = 0; j < arg0->n[i]; j++) {
            p.x = arg0->m[i]->v[j].x << 11;
            p.y = arg0->m[i]->v[j].y << 11;
            p.z = arg0->m[i]->v[j].z << 11;
            d.x = D_8007A0E4.a.x - p.x;
            d.y = D_8007A0E4.a.y - p.y;
            d.z = D_8007A0E4.a.z - p.z;
            t = math_dot_product(&d, &D_8007A0E4.b);
            t = math_mul_fixed(t, t);
            if (t <= r1) {
                old = p;
                if (t <= r0) {
                    math_scale_vector(&d, &D_8007A0E4.b, D_8007A0E4.x30 - math_mul_fixed(inv0, t));
                    if (side) {
                        p.x -= d.x;
                        p.y -= d.y;
                        p.z -= d.z;
                    } else {
                        p.x += d.x;
                        p.y += d.y;
                        p.z += d.z;
                    }
                } else {
                    t = func_8003E284(t) << 2;
                    t = math_mul_fixed(t - D_8007A0E4.x30, inv1);
                    t = math_mul_fixed(t, k);
                    s = d.x + d.z;
                    if (s < 0) {
                        s = -s;
                    }
                    s >>= 7;
                    s <<= 7;
                    s = s % 1024;
                    s <<= 6;
                    if (s <= 0x7FFF) {
                        s -= 0x10000;
                    }
                    t = math_mul_fixed(t, s);
                    n.x = arg0->p[i][j].bx << 9;
                    n.y = arg0->p[i][j].by << 9;
                    n.z = arg0->p[i][j].bz << 9;
                    math_scale_vector(&d, &n, t);
                    p.x += d.x;
                    p.y += d.y;
                    p.z += d.z;
                }
                car_move_shown_body_point(&p, i, j, arg0);
                n.x = arg0->m[i]->v[j].nx << 4;
                n.y = arg0->m[i]->v[j].ny << 4;
                n.z = arg0->m[i]->v[j].nz << 4;
                v.x = p.x - old.x;
                v.y = p.y - old.y;
                v.z = p.z - old.z;
                math_scale_vector(&v, &v, 0x30000);
                n.x += v.x;
                n.y += v.y;
                n.z += v.z;
                arg0->m[i]->v[j].nx = n.x / 16;
                arg0->m[i]->v[j].ny = n.y / 16;
                arg0->m[i]->v[j].nz = n.z / 16;
            }
        }
    }
}
