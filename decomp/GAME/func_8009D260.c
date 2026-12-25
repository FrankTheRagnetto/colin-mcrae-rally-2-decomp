/* car_collide_with_scenery - Checks one car against all the scenery in the four map squares around it: solid things stop it, light things are knocked over, soft things only slow it down. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r[3]; } Mat;
typedef struct { s32 m[3][3]; Vec t; } Frame;
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
typedef struct {
    u8 p0[0x244];
    Vec v244[8];
    Vec v2A4;
    u8 p2B0[0x6C];
    Mat m31C;
    u8 p340[0x3CC];
    s32 f70C;
    u8 p710[0x362];
    s16 fA72[5];
    s16 fA7C[5];
    u8 pA86[0x16];
    s16 fA9C;
    s16 fA9E[3];
    u8 pAA4[0x16];
    s8 fABA;
    u8 pABB[0x23];
    s8 fADE;
    s8 fADF;
    u8 pAE0[0x28];
    s8 fB08[8];
} Car;
typedef struct { s32 l, w, hi, lo; Vec dir, side; u8 done; u8 p29[0x63]; Vec *pts; Vec *org; } Box;
typedef struct { u8 p[10]; s16 h; } Info;
#define D48 D_800DE048
typedef struct { u8 p[8]; Info *info; s32 fl; } Kind;
typedef struct { s32 f0; Vec pos; Kind *kind; } Node;
typedef struct { s32 r; s32 f4; } Def;
typedef struct { Node *node; Def *def; } Ref;
typedef struct { s32 x, z; s32 p[5]; } Sec;
typedef struct { s32 r, h; Vec pos; } Cyl;
extern Sec *D_8005837C;
extern Box D_800DB838[];
extern Box D_800DE048;
extern u8 D_800DE0E8;
extern s32 D_800DE0EC;
extern Vec D_800DE0F4;
#define CR D_800DE0EC
#define CI (((s32 *)&D_800DE0F4)[-2])
#define CH (((s32 *)&D_800DE0F4)[-1])
#define CP D_800DE0F4
void car_build_collision_box(Box *, Mat *, Vec *, Vec *);
void trk_build_object_collision_box(Box *, Ref *, Vec *);
s32 car_hit_box_object(Car *, Ref *, Box *, Box *);
s32 car_hit_round_object(Car *, Box *, s32);
s32 car_react_to_scenery_hit(Car *, Ref *, Vec *, s32);
Ref **trk_get_fixed_objects(s32, s32 *);
Ref **trk_get_knockable_objects(s32, s32 *);
void trk_get_object_position(Vec *, Ref **);
s32 trk_is_object_standing(Ref **, s32);
void trk_knock_down_object(Ref *, s32, s32);

#define G2(x, r) (((x) >= 0 ? (x) : -(x)) > (r))
#define G1(x, r) (ABS(x) > (r))
#define G3(x, r) ((x) >= 0 ? (x) > (r) : -(x) > (r))
#define ABS(x) ((x) < 0 ? -(x) : (x))

static __inline__ u8 Near(Vec *a, Vec *b, s32 r1, s32 r2) {
    Vec d;
    s32 r;
    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    r = r1 + r2;
    if (ABS(d.x) > r || ABS(d.y) > r || ABS(d.z) > r) return 0;
    return math_dot_product(&d, &d) < math_mul_fixed(r1 + r2, r1 + r2);
}

static __inline__ u8 Cone(Car *c, Box *b) {
    Vec d;
    s32 s, t, l, w;
    d.x = CP.x - b->org->x;
    d.y = CP.y - b->org->y;
    d.z = CP.z - b->org->z;
    d.y = 0;
    s = math_dot_product(&d, &b->dir);
    t = math_dot_product(&d, &b->side);
    if (ABS(s) <= b->l || ABS(t) <= b->w) {
        l = b->l + CR; w = b->w + CR;
        if (ABS(s) <= l && ABS(t) <= w) car_apply_rough_ground(c);
    }
    return 0;
}

static __inline__ s32 Hit(Car *c, Ref *p, Box *b) { return car_hit_box_object(c, p, b, &D48); }
static __inline__ s32 Hit4(Car *c, Ref *p, Box *b, Box *q) { return car_hit_box_object(c, p, b, q); }
static __inline__ Box *Get2(s8 i) { return &D_800DB838[i]; }
static __inline__ Box *Get3(Car *c) { return &D_800DB838[c->fABA]; }
static __inline__ void Mk(Box *b, Ref *p, Vec *v) { b->done = 0; trk_build_object_collision_box(b, p, v); }
static __inline__ void Rs(Box *b) { b->done = 0; }
static __inline__ Box *Get(s32 i) { return &D_800DB838[i]; }
u8 car_collide_with_scenery(Car *arg0) {
    s16 id[4];
    Vec v;
    s32 n;
    Ref *p;
    s32 k, type;
    s32 j;
    u8 hit;
    Box *dst = &D_800DE048;
    Box *box;
hit = 0;
box = &D_800DB838[arg0->fABA];
arg0->fADF = 0;
for (j = 0; j < 8; j++) {
        arg0->fB08[j] = 0;
    }
    id[0] = arg0->fA9C;
    for (j = 0; j < 3; j++) {
        id[j + 1] = arg0->fA9E[j];
    }
    for (type = 0; type < 2; type++) {
        for (k = 0; k < 4; k++) {
            if (id[k] >= 0) {
                if (type == 0) {
                    Ref **r = trk_get_fixed_objects(id[k], &n);
                    p = r ? *r : 0;
                } else {
                    Ref **r = trk_get_knockable_objects(id[k], &n);
                    p = r ? *r : 0;
                }
                { s32 i;
                for (i = 0; i < n; i++, p++) {
                    Node *node = p->node;
                    if (type == 0) {
                        v = node->pos;
                    } else {
                        trk_get_object_position(&v, &p);
                    }
                    v.x += D_8005837C[id[k]].x;
                    v.z += D_8005837C[id[k]].z;
                    if (p->def->f4 == 0) {
                        D_800DE0E8 = 0;
                    } else {
                        D_800DE0E8 = 1;
                    }
                    hit = Near(&arg0->v2A4, &v, arg0->f70C, p->def->r);
                    if (hit) {
                        u8 ok;
                        hit = 0;
                        ok = 1;
                        if (type == 1) {
                            ok = (u8)trk_is_object_standing(&p, arg0->fABA) != 0;
                        }
                        if (ok) {
                            car_build_collision_box(box, &arg0->m31C, &arg0->v2A4, arg0->v244);
                            if (D_800DE0E8) {
                                dst->done = 0;
                                trk_build_object_collision_box(dst, p, &v);
                            } else {
                                CP = v;
                                CI = p->def->r;
                                CH = p->node->kind->info->h << 8;
                            }
                            if (D_800DE0E8) {
                                hit = car_hit_box_object(arg0, p, box, dst);
                            } else if (node->kind->fl & 0x4000) {
                                hit = Cone(arg0, box);
                            } else if (node->kind->fl & 0x2000000) {
                                hit = car_hit_round_object(arg0, box, 0);
                            } else {
                                hit = car_hit_round_object(arg0, box, 0x10000);
                            }
                            if (hit && (u8)car_react_to_scenery_hit(arg0, p, &v, 0)) {
                                trk_knock_down_object(p, id[k], arg0->fABA);
                            }
                        }
                    }
                } }
            }
        }
    }
    arg0->fADE = arg0->fADF;
    for (j = 0; j < arg0->fADE; j++) {
        arg0->fA72[j] = arg0->fA7C[j];
    }
    return hit;
}
