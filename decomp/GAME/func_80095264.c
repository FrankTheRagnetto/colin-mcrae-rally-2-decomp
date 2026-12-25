/* car_init_damage - Prepares every car's damage at the start of a race: lists its body parts, sets how fragile each component is, loads damage carried over from earlier stages and applies it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { Vec r[3]; } Mat;
typedef struct { s32 m[3][3]; Vec t; } Frame;
#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))
typedef struct Node { s32 f0; struct Node *next; struct Node *child; s32 fC; u8 *model; u8 type; u8 p15[0x9F]; u8 fB4; } Node;
typedef struct {
    u8 p0[0x6DC];
    Node *root;
    u8 p6E0[0x3DA];
    s8 fABA;
} Car;
typedef struct {
    u8 *m[15];
    Node *node[15];
    void *p[15];
    Vec v1[15];
    Vec v2[15];
    s32 f21C[9];
    s32 f240[34];
    s32 f2C8[34];
    s32 f350[34];
    u8 p3D8[0x38];
    s32 x0, x1, z0, z1;
    s32 n[15];
    s32 cnt;
    s8 f460[9];
    s8 f469, f46A;
    s8 f46B[8];
    s8 f473[17];
} Obj;
typedef struct { s8 d[12]; s8 k; } Row;
typedef struct { Row r[20]; u8 f104, f105; } TabA;
typedef struct { s8 d[0x29]; } TabB;
typedef struct { TabA a; TabB b; } Rec;
typedef struct { TabA a[2]; TabB b[2]; s8 f25E; } Save;
extern Obj *D_800D6F60;
extern Save *D_800D6F64;
extern u8 D_800DB6E0[];
#define EQ(n) (TypeB(n) != 0x14)

s32 race_get_view_count(void);
Rec *car_get_carried_state(s32);
s32 race_has_rival_cars(void);
s32 race_get_current_turn(void);
void car_reset_loose_panels(Car *);
void car_init_loose_panel_tables(void);
void car_reset_loose_panel_counter(void);
void car_register_loose_panel(Car *, Node *, s32);
void car_rebuild_damage(Car *);
void car_attach_body_shapes(s32, Node *, Obj *);
void car_reset_damage_stub(Car *);
Car *car_get(s32);

static __inline__ s32 Is(Node *n, s32 t) { return n->type == t; }
static __inline__ s32 Slot(u8 t) { return t - 5; }
static __inline__ s32 SlotS(s32 t) { return t - 5; }
static __inline__ s32 SlotN(Node *n) { return n->type - 5; }
static __inline__ s32 End(Node *n) { return n->type == 0x14; }
static __inline__ u8 EndB(Node *n) { return n->type == 0x14; }
static __inline__ s32 Type(Node *n) { return n->type; }
static __inline__ u8 TypeB(Node *n) { return n->type; }
static __inline__ void Add(Obj *o, Node *n) {
    s32 k = n->type - 5;
    u8 *m = n->model;
    if (m != 0 && n->fB4 == 0) {
        m += 0x18;
        o->node[k] = n;
        o->m[k] = m;
        o->n[k] = gfx_count_model_points(o->m[k]);
        if (o->m[k] != 0 && o->n[k] > 0) {
            o->cnt++;
        }
    }
}

static __inline__ void Walk(Obj *o, Node *n) {
    while (n && n->type != 0x14) {
        Add(o, n);
        n = n->child;
    }
}

static __inline__ s32 Ok(Node *n) { if (n->type == 0x14) return 0; return 1; }
static __inline__ s32 Ok2(Node *n) { if (n != 0) { if (n->type == 0x14) return 0; return 1; } return 0; }
static __inline__ s32 AddOk(Obj *o, Node *n) { if (n->type == 0x14) return 0; Add(o, n); return 1; }
static __inline__ Node *Step(Obj *o, Node *n) { if (n->type == 0x14) return 0; Add(o, n); return n->child; }
static __inline__ Node *Sel(Node *n) { if (n->type == 0x14) return 0; return n; }
static __inline__ s32 Kind(Node *n) { if (n->type == 0x14) return -1; return n->type; }
static __inline__ s32 Kind5(Node *n) { if (n->type == 0x14) return -1; return n->type - 5; }
static __inline__ s32 Ok4(Node *n) { switch (n->type) { case 0x14: return 0; default: return 1; } }
static __inline__ s32 Ok5(Node *n) { if (n->type != 0x14) return 1; return 0; }
static __inline__ s32 Ok6(Node *n) { if (n->type == 0x14) { return 0; } else { return 5; } }
static __inline__ void AddT(Obj *o, Node *n) { if (n->type == 0x14) return; Add(o, n); }
void car_init_damage(u8 arg0, u8 arg1, s16 *arg2, s16 arg3) {
    s32 q, i, j;

    car_init_loose_panel_tables();
    if (!arg0) {
        car_reset_loose_panel_counter();
    }
    for (q = arg3, q--; q >= 0; q--) {
        s32 id = arg2[q];
        Car *car = car_get(id);
        Obj *o;
        Save *s;
        Node *n;
        Node *p;

        car_reset_loose_panels(car);
        o = &D_800D6F60[id];
        s = &D_800D6F64[id];
        o->cnt = 0;
        if (car->root != 0) {
            o->z1 = 0;
            o->z0 = 0;
            o->x1 = 0;
            o->x0 = 0;
            { Node *r = car->root; u8 t = r->type; if (t != 0x14) Add(o, r); }
            for (n = car->root->child; n; n = p->next) {
                p = n;
                while (n) {
                    if (n->type == 0x14) { n = 0; break; }
                    Add(o, n);
                    n = n->child;
                }
            }
            for (i = 0; i < 15; i++) {
                u8 moved = 0;
                if (o->node[i] == 0) {
                    for (j = i; j < 14; j++) {
                        if (o->node[j] != 0 || o->node[j + 1] != 0) moved = 1;
                        o->m[j] = o->m[j + 1];
                        o->node[j] = o->node[j + 1];
                        o->p[j] = o->p[j + 1];
                        o->n[j] = o->n[j + 1];
                        o->v1[j] = o->v1[j + 1];
                        o->v2[j] = o->v2[j + 1];
                    }
                    if (moved) i--;
                }
            }
            for (i = 0; i < o->cnt; i++) {
                car_register_loose_panel(car, o->node[i], i);
            }
            o->f460[0] = 4;
            o->f460[1] = 5;
            o->f460[2] = 1;
            o->f460[3] = 2;
            o->f460[4] = 8;
            o->f460[5] = 9;
            for (i = 0; i < 9; i++) {
                o->f21C[i] = 0;
            }
            o->f469 = 0;
            o->f46A = 0;
            for (i = 0; i < 34; i++) {
                o->f240[i] = 0;
                o->f350[i] = 0;
            }
            for (i = 0; i < 8; i++) {
                o->f473[i] = 0;
                o->f46B[i] = 0;
            }
            o->f2C8[0] = 0x4CCC;
            o->f2C8[1] = 0x4CCC;
            o->f2C8[2] = 0x9999;
            o->f2C8[3] = 0x9999;
            o->f2C8[4] = 0x4CCC;
            o->f2C8[5] = 0x4CCC;
            o->f2C8[6] = 0x4CCC;
            o->f2C8[7] = 0x4CCC;
            o->f2C8[8] = 0x9999;
            o->f2C8[9] = 0x9999;
            o->f2C8[10] = 0x4CCC;
            o->f2C8[11] = 0x4CCC;
            o->f2C8[12] = 0x9999;
            o->f2C8[13] = 0x9999;
            o->f2C8[14] = 0x9999;
            o->f2C8[15] = 0x4CCC;
            o->f2C8[16] = 0x9999;
            o->f2C8[17] = 0x9999;
            o->f2C8[18] = 0x10000;
            o->f2C8[19] = 0x10000;
            o->f2C8[20] = 0x10000;
            o->f2C8[21] = 0x10000;
            o->f2C8[22] = 0x10000;
            o->f2C8[23] = 0x6666;
            o->f2C8[24] = 0x9999;
            o->f2C8[25] = 0x4CCC;
            o->f2C8[26] = 0x10000;
            o->f2C8[27] = 0x10000;
            o->f2C8[28] = 0x10000;
            o->f2C8[29] = 0x10000;
            o->f2C8[30] = 0x10000;
            o->f2C8[31] = 0x10000;
            o->f2C8[32] = 0x10000;
            o->f2C8[33] = 0x10000;
            if (!arg1) {
                s->f25E = 0;
            }
            if (car->fABA < (u8)race_get_view_count()) {
                Rec *r = car_get_carried_state(car->fABA + (u8)race_get_current_turn());
                if (!arg1) {
                    s->a[1] = r->a;
                    s->b[1] = r->b;
                }
                s->a[0] = r->a;
                s->b[0] = r->b;
                if (s->a[0].f104 == 0) {
                    for (i = 0; i < 20; i++) {
                        if (!arg1) {
                            s->a[1].r[i].k = -1;
                        }
                        s->a[0].r[i].k = -1;
                    }
                }
            }
            car_attach_body_shapes(car->fABA, car->root, o);
            car_rebuild_damage(car);
            if (!(u8)race_has_rival_cars() && D_800DB6E0[car->fABA]) {
                car_reset_damage_stub(car);
            }
        }
    }
    if (arg0) {
        car_reset_loose_panel_counter();
    }
}
