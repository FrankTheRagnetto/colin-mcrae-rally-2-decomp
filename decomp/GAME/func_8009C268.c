/* car_collide_box_with_cylinder - Tests whether a car touches a round object, such as a post or a tree trunk, on a side or on a corner, and moves the car out of it. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { s32 w, l, x8, xC; V ax; V ay; s32 x28; V pts[4]; u8 pad5C[0x30]; V *corner; V *pos; } Box;
typedef struct { s32 r, x4; V pos; } Ball;
extern V D_800DBBC0;
extern Ball D_800DE0EC;
extern V D_800DE0F4;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
s32 func_8003E284(s32);

#define ABS(a) ((a) < 0 ? -(a) : (a))

u8 car_collide_box_with_cylinder(Box *arg0, s32 *arg1, s32 *arg2, s32 arg3) {
    V d, n;
    s32 t;
    s32 t1 = 0, t2 = 0;
    u8 res = 0;
    s32 a, b, na, nb, i, w, l, best, rr, dd, bb, aa;
    u8 h1, h2;

    t = 0;
    d.x = D_800DE0F4.x - arg0->pos->x;
    d.y = D_800DE0F4.y - arg0->pos->y;
    d.z = D_800DE0F4.z - arg0->pos->z;
    d.y = 0;
    math_divide_vector(&n, &d, math_vector_length(&d));
    na = math_dot_product(&n, &arg0->ax);
    nb = math_dot_product(&n, &arg0->ay);
    a = math_dot_product(&d, &arg0->ax);
    b = math_dot_product(&d, &arg0->ay);
    if (arg0->w >= ABS(a) || arg0->l >= ABS(b)) {
        w = arg0->w + D_800DE0EC.r;
        l = arg0->l + D_800DE0EC.r;
        if (w >= ABS(a) && l >= ABS(b)) {
            h1 = h2 = 0;
            best = 0x7D000000;
            if (na > 0x41) {
                t1 = math_div_fixed(w - a, na);
                h1 = 1;
            } else if (na < -0x41) {
                t1 = math_div_fixed(ABS(-w - a), -na);
                h1 = 1;
            }
            if (nb > 0x41) {
                t2 = math_div_fixed(l - b, nb);
                h2 = 1;
            } else if (nb < -0x41) {
                t2 = math_div_fixed(ABS(-l - b), -nb);
                h2 = 1;
            }
            if (h1 && t1 < best) {
                best = t1;
                res = 1;
            }
            if (h2 && t2 < best) {
                best = t2;
                res = 2;
            }
            if (t < best && (h2 || h1)) {
                t = best;
            }
        }
    } else {
        if (a > 0) {
            i = b > 0;
        } else {
            i = 2;
            if (b > 0) {
                i = 3;
            }
        }
        rr = math_mul_fixed(D_800DE0EC.r, D_800DE0EC.r);
        {
            V *q = (V *)((u8 *)&D_800DE0EC + 8);
            V *p = (V *)(i * 12 + (u32)arg0 + 0x2C);
            d.x = q->x - p->x;
            d.y = q->y - p->y;
            d.z = q->z - p->z;
        }
        dd = math_mul_fixed(d.x, d.x) + math_mul_fixed(d.z, d.z);
        if (rr >= dd) {
            bb = math_mul_fixed(n.x, d.x) + math_mul_fixed(n.z, d.z);
            aa = math_mul_fixed(n.x, n.x) + math_mul_fixed(n.z, n.z);
            i = math_mul_fixed(bb, bb);
            i -= math_mul_fixed(aa, dd - rr);
            if (i >= 0) {
                i = func_8003E284(i) * 4;
                t = math_div_fixed(i - bb, aa);
            }
            res = 3;
        }
    }
    if (res) {
        if (t > 0) {
            math_scale_vector(&n, &n, -math_mul_fixed(t, arg3));
            arg0->pos->x += n.x;
            arg0->pos->y += n.y;
            arg0->pos->z += n.z;
            for (i = 0; i < 8; i++) {
                arg0->corner[i].x += n.x;
                arg0->corner[i].y += n.y;
                arg0->corner[i].z += n.z;
            }
            for (i = 0; i < 4; i++) {
                V *q = (V *)((u8 *)arg0 + i * 12 + 0x2C);
                q->x += n.x;
                q->y += n.y;
                q->z += n.z;
            }
            D_800DBBC0 = n;
        } else {
            D_800DBBC0.x = 0;
            D_800DBBC0.y = 0;
            D_800DBBC0.z = 0;
        }
        *arg1 = math_div_fixed(math_mul_fixed(a, arg0->w), arg0->w + D_800DE0EC.r);
        *arg2 = math_div_fixed(math_mul_fixed(b, arg0->l), arg0->l + D_800DE0EC.r);
    }
    return res;
}
