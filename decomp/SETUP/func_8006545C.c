/* car_dent_shown_body_round - Dents the car shown in the set-up screens as if it had hit a post or a corner: points around a line through the hit are pushed in and the edge is crumpled. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { V3 pos, dir, n; s32 r, p28, p2C, push, range, amp; } Hit;
typedef struct { s16 x, y, z, nz, nx, ny; } Vtx;
typedef struct { s32 p0, p4; Vtx *v; } Mesh;
typedef struct { u8 pad[9]; s8 x, y, z; u8 padC[4]; } Dir;
typedef struct { Mesh *m[30]; Dir *d[1]; u8 pad7C[0x1D0]; u16 n[15]; u8 count; } Body;
extern Hit D_8007A0E4;
s32 math_dot_product(V3 *, V3 *);
void math_scale_vector(V3 *, V3 *, s32);
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
s32 func_8003E284(s32);
void car_move_shown_body_point(V3 *, s32, s32, Body *);
#define ADD(o, a, b) (o).x = (a).x + (b).x; (o).y = (a).y + (b).y; (o).z = (a).z + (b).z
#define SUB(o, a, b) (o).x = (a).x - (b).x; (o).y = (a).y - (b).y; (o).z = (a).z - (b).z

static __inline__ void add(V3 *o, V3 *a, V3 *b) { ADD(*o, *a, *b); }
static __inline__ void add2(V3 *o, V3 *b) { o->x += b->x; o->y += b->y; o->z += b->z; }

void car_dent_shown_body_round(Body *b) {
    V3 d, p, q, n, old;
    s32 r2, invr, invw, range2, amp;
    s32 i, j, t, a;

    if (math_dot_product(&D_8007A0E4.pos, &D_8007A0E4.dir) >= 0) math_scale_vector(&D_8007A0E4.dir, &D_8007A0E4.dir, -0x10000);
    math_scale_vector(&d, &D_8007A0E4.dir, D_8007A0E4.push);
    ADD(D_8007A0E4.pos, D_8007A0E4.pos, d);
    r2 = math_mul_fixed(D_8007A0E4.r, D_8007A0E4.r);
    invr = math_reciprocal_fixed(D_8007A0E4.r);
    range2 = math_mul_fixed(D_8007A0E4.range + D_8007A0E4.r, D_8007A0E4.range + D_8007A0E4.r);
    invw = math_reciprocal_fixed(D_8007A0E4.range);
    amp = math_mul_fixed(D_8007A0E4.amp, 0x3333);
    for (i = 0; i < b->count; i++) {
        for (j = 0; j < b->n[i]; j++) {
            p.x = b->m[i]->v[j].x << 11;
            p.y = b->m[i]->v[j].y << 11;
            p.z = b->m[i]->v[j].z << 11;
            SUB(q, D_8007A0E4.pos, p);
            math_scale_vector(&d, &D_8007A0E4.n, math_dot_product(&q, &D_8007A0E4.n));
            SUB(q, q, d);
            t = math_dot_product(&q, &q);
            if (range2 >= t) {
                old = p;
                if (r2 >= t) { 
                    math_scale_vector(&q, &D_8007A0E4.dir, D_8007A0E4.r - math_mul_fixed(invr, t));
                } else {
                    t = func_8003E284(t) * 4;
                    t = math_mul_fixed(math_mul_fixed(t - D_8007A0E4.r, invw), amp);
                    a = q.x + q.z;
                    if (a < 0) a = -a;
                    a >>= 7;
                    a <<= 7;
                    a = a % 1024;
                    a <<= 6;
                    if (a <= 0x7FFF) a -= 0x10000;
                    t = math_mul_fixed(t, a);
                    n.x = b->d[i][j].x << 9;
                    n.y = b->d[i][j].y << 9;
                    n.z = b->d[i][j].z << 9;
                    math_scale_vector(&q, &n, t);
                }
                p.x += q.x; p.y += q.y; p.z += q.z;  do { car_move_shown_body_point(&p, i, j, b);
                n.x = b->m[i]->v[j].nx << 4;
                n.y = b->m[i]->v[j].ny << 4;
                n.z = b->m[i]->v[j].nz << 4;
                SUB(d, p, old); 
                math_scale_vector(&d, &d, 0x30000);
                ADD(n, n, d);
                b->m[i]->v[j].nx = n.x / 16;
                b->m[i]->v[j].ny = n.y / 16;
                b->m[i]->v[j].nz = n.z / 16; } while (0);
             }
        }
    }
}
