/* car_draw_aerial - Draws one of a car's aerials as a thin line: bent into a curve of three pieces while it stands, a single straight piece on the ground once broken off; it fades out between 10 and 50 metres from the camera. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { V3 pos; V3 to; s32 unk18, unk1C; u8 on; } Obj;
typedef struct { V3 pos; V3 dir; s32 len; s32 unk1C; } Def;
typedef struct { s32 m[3][3]; V3 t; } Mat;
typedef struct { u8 p0[0x78]; Mat m; u8 p1[0xB5 - 0xA8]; u8 on; } Node;
typedef struct { u8 a[0x6DC]; Node *f6DC; u8 b[0x18]; Node *f6F8; u8 c[0xABA - 0x6FC]; s8 idx; } Car;
extern s32 D_800D6EC0;
extern Obj **D_800DA474;
extern Def *D_800DA4E4[];
extern Car *D_800DA540;
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_rotate_vector(V3 *, V3 *, Mat *);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_vector_length(V3 *);
void math_get_matrix_position(V3 *, Mat *);
void gfx_queue_line(V3 *, V3 *, Col *, Col *);
#define ADD(d, a, b) (d).x = (a).x + (b).x; (d).y = (a).y + (b).y; (d).z = (a).z + (b).z
#define SUB(d, a, b) (d).x = (a).x - (b).x; (d).y = (a).y - (b).y; (d).z = (a).z - (b).z

static inline s32 fade(V3 *d, V3 *a, V3 *b) {
    s32 l;

    SUB(*d, *a, *b);
    if (__builtin_abs(d->x) > 0x320000 || __builtin_abs(d->y) > 0x320000 || __builtin_abs(d->z) > 0x320000) {
        l = 0;
    } else {
        l = math_vector_length(d);
        if (l > 0x320000) {
            l = 0;
        } else {
            l -= 0xA0000;
            if (l <= 0) {
                l = 0x10000;
            } else {
                l = math_mul_fixed(l, 0x666);
                if (l > 0x10000) {
                    l = 0x10000;
                }
                l = 0x10000 - l;
            }
        }
    }
    return l;
}

void car_draw_aerial(u8 arg0, V3 *arg1, u8 arg2) {
    V3 eye, up, ex, ez, dir, p, q, base, d, v;
    Col c;
    Obj *o;
    Def *f;
    Mat *m;
    V3 *n;
    s32 i, k, w, g;
    Car *car = D_800DA540;

    o = &D_800DA474[car->idx][arg0];
    f = &D_800DA4E4[car->idx][arg0];
    c.a = 2;
    if (o->on) {
        w = fade(&d, arg1, &o->pos);
        if (w > 0) {
            g = math_mul_fixed(0x820000, w) >> 16;
            if (g > 255) {
                g = 255;
            } else if (g < 0) {
                g = 0;
            }
            c.r = c.g = c.b = g;
            p = o->pos;
            q = o->to;
            gfx_queue_line(&p, &q, &c, &c);
        }
    } else if (arg2) {
        if (car->f6F8 != 0 && car->f6F8->on != 0) {
            m = &car->f6F8->m;
        } else {
            m = &car->f6DC->m;
        }
        v = o->pos;
        math_get_matrix_position(&eye, m);
        math_rotate_vector(&p, &f->pos, m);
        ADD(p, p, eye);
        n = &f->dir;
        w = fade(&d, &p, arg1);
        if (w > 0) {
            g = math_mul_fixed(0x820000, w) >> 16;
            if (g > 255) {
                g = 255;
            } else if (g < 0) {
                g = 0;
            }
            c.r = c.g = c.b = g;
            v.x = math_mul_fixed(v.x, D_800D6EC0);
            v.z = math_mul_fixed(v.z, D_800D6EC0);
            math_divide_vector(&v, &v, math_vector_length(&v));
            math_scale_vector(&v, &v, f->len);
            math_rotate_vector(&up, n, m);
            math_scale_vector(&up, &up, math_mul_fixed(v.y, math_reciprocal_fixed(0x30000)));
            if (n->x == 0) {
                ex.x = 0x10000;
                ex.y = 0;
                ex.z = 0;
            } else {
                d.x = 0x10000;
                d.y = 0;
                d.z = 0;
                math_scale_vector(&ex, n, n->x);
                SUB(ex, d, ex);
                math_divide_vector(&ex, &ex, math_vector_length(&ex));
            }
            if (n->z == 0) {
                ez.x = 0;
                ez.y = 0;
                ez.z = 0x10000;
            } else {
                d.x = 0;
                d.y = 0;
                d.z = 0x10000;
                math_scale_vector(&ez, n, n->z);
                SUB(ez, d, ez);
                math_divide_vector(&ez, &ez, math_vector_length(&ez));
            }
            math_scale_vector(&ex, &ex, v.x);
            math_scale_vector(&ez, &ez, v.z);
            ADD(d, ex, ez);
            math_rotate_vector(&dir, &d, m);
            base = p;
            for (i = 1; i < 4; i++) {
                k = math_mul_fixed(math_reciprocal_fixed(0x30000), i << 16);
                math_scale_vector(&ez, &dir, math_mul_fixed(k, k));
                ADD(q, base, ez);
                math_scale_vector(&ex, &up, i << 16);
                ADD(q, q, ex);
                gfx_queue_line(&p, &q, &c, &c);
                p = q;
            }
        }
    }
}
