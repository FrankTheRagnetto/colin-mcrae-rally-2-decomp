/* car_hit_box_object - Checks a car against a box-shaped piece of scenery and, if they touch, works out where on the car the hit is and which way it pushes back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 p[0x2C]; V3 v; } Off;
typedef struct { u8 p[0x244]; V3 v; } Pts;
typedef struct {
    u8 p0[0x10];
    V3 ax;
    V3 az;
    u8 p1[0x4];
    V3 pt[4];
    u8 p2[0x30];
    V3 *f8C;
    V3 *pos;
} Box;
typedef struct {
    u8 p0[0x244];
    V3 pt[8];
    V3 pos;
    V3 old;
    u8 p1[0x2DC];
    V3 hit;
    u8 p2[0x14C];
    void *m;
    u8 p3[0x3C6];
    u8 id;
} Car;
typedef struct {
    u8 p0[0xC];
    u32 flags;
} Def;
typedef struct {
    u8 p0[0x10];
    Def *def;
} Mdl;
typedef struct { Mdl *mdl; } Obj;
extern V3 D_800DBBC0;
extern s8 D_800DBC08[];
extern s8 D_800DBC0C[];
extern V3 D_800DD41C;
extern s32 D_800DD428;
extern s8 D_800DE02C[];
extern s8 D_800DE030;
extern s8 D_800DE040[];
extern s8 D_800DE044;
extern s32 D_800DE364;
void math_rotate_vector_inverse(V3 *, V3 *, void *);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_vector_length(V3 *);
u8 car_collide_box_with_box(Box *, Box *, V3 *, s32);
void car_start_push_chain(u8, s32, V3 *, s32);
#define SUB(d, a, b) d.x = a.x - b.x; d.y = a.y - b.y; d.z = a.z - b.z;
#define ADD(d, a) d.x += a.x; d.y += a.y; d.z += a.z;
#define DEC(d, a) d.x -= a.x; d.y -= a.y; d.z -= a.z;
#define TURN(ax_) if (math_dot_product(&nrm, &ax_) < 0) { DEC(nrm, ax_) } else { ADD(nrm, ax_) }

static inline u8 isFixed(Obj *o) { if (o->mdl->def->flags & 0x2000000) return 1; return 0; }
static inline s32 isFixed2(Obj *o) { return (o->mdl->def->flags & 0x2000000) != 0; }

s32 car_hit_box_object(Car *car, Obj *obj, Box *a, Box *b) {
    V3 d, nrm, p, e;
    s32 i, n = 0;
    u8 fixed, hit;

    fixed = 0;
    if (obj->mdl->def->flags & 0x2000000) fixed = 1;

    if (fixed) hit = car_collide_box_with_box(a, b, &car->old, 0x10000);
    else hit = car_collide_box_with_box(a, b, &car->old, 0);
    if (hit) {
        p.x = 0;
        p.y = 0;
        p.z = 0;
        nrm.x = 0;
        nrm.y = 0;
        nrm.z = 0;
        if (D_800DE044 > 0) {
            for (i = 0; i < D_800DE044; i++) {
                d.x = (car->pt + D_800DE040[i])->x - car->pos.x; d.y = (car->pt + D_800DE040[i])->y - car->pos.y; d.z = (car->pt + D_800DE040[i])->z - car->pos.z;
                d.y = 0;
                ADD(p, d)
                if (D_800DBC0C[i] == 0) {
                    TURN(b->ax)
                } else {
                    TURN(b->az)
                }
            }
            n += D_800DE044;
        }
        if (D_800DE030 > 0) {
            for (i = 0; i < D_800DE030; i++) {
                d = b->pt[D_800DE02C[i]];
                d.y = b->pos->y;
                DEC(d, car->pos)
                d.y = 0;
                ADD(p, d)
                if (D_800DBC08[i] == 0) {
                    TURN(a->ax)
                } else {
                    TURN(a->az)
                }
            }
            n += D_800DE030;
        }
        math_divide_vector(&p, &p, n << 16);
        math_divide_vector(&nrm, &nrm, math_vector_length(&nrm));
        if (!fixed && (D_800DE044 == 0 || D_800DE030 == 0)) {
            math_scale_vector(&d, &nrm, math_dot_product(&D_800DBBC0, &nrm));
            SUB(e, d, D_800DBBC0)
            a->pos->x += e.x;
            a->pos->y += e.y;
            a->pos->z += e.z;
            for (i = 0; i < 8; i++) {
                a->f8C[i].x += e.x;
                a->f8C[i].y += e.y;
                a->f8C[i].z += e.z;
            }
            for (i = 0; i < 4; i++) {
                V3 *q = &((Off *)((V3 *)a + i))->v;
                q->x += e.x;
                q->y += e.y;
                q->z += e.z;
            }
            car_start_push_chain(car->id, -1, &d, 1);
        }
        D_800DD41C = nrm;
        math_rotate_vector_inverse(&car->hit, &p, car->m);
        D_800DE364 = 0x8000;
        D_800DD428 = 0x1570A;
    }
    return hit;
}
