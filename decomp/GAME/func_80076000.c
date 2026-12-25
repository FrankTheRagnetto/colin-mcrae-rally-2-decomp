/* car_hit_wall - Handles a car running into a wall: pushes it out, bounces it, slows it by scraping and throws sparks on some kinds of wall. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 pad0[0x2C]; V p[8]; } Box;
typedef struct {
    u8 pad0[0x244]; V x244[8]; V pos; u8 pad2B0[0x6C]; V r[3]; u8 pad340[0x84]; V vel;
    u8 pad3D0[0x6EA]; u8 id; u8 padABB[0x3A]; u8 xAF5;
} Car;
typedef struct { u8 pad0[0x18]; s32 flags; } Obj;
extern s32 D_800D6CD0[];
extern s32 D_800D6D38[];
extern s32 D_800D6EC0;
extern Car *D_800DA5B8;
extern Box *D_800DA5BC;
extern Obj *D_800DA5C0;
extern u8 D_800DA5C4, D_800DA5C5, D_800DA5C6, D_800DA5C7, D_800DA5C8;
extern s32 D_800DA5CC[4];
extern u8 D_800DA5DC[4];
extern u8 D_800DA5E0[4];
extern s32 D_800DA5E4;
extern Obj *D_800DA5E8;
extern V D_800DA60C, D_800DA62C;
extern u8 D_800DA639;
extern s32 D_800DA63C;
extern V D_800DA64C, D_800DA65C, D_800DA66C;
extern u8 D_800DA678;
s32 math_mul_fixed(s32, s32);
void math_cross_product(V *, V *, V *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
u8 car_check_wall_ends(s8);
s32 car_check_two_sided_wall(void);
s32 car_check_one_sided_wall(void);
void car_find_corners_past_wall(void);
void car_apply_hit(V *, V *, s32);
void gfx_spawn_impact_particles(s32, V *, Car *, V *, s32, s32);
void car_build_collision_box(Box *, V *, V *, V *);
void car_start_push_chain(u8, s32, V *, s32);

static inline V *cp(Car *c, s32 i) { return (V *)(i * 12 + (u32)c + 0x244); }
static inline V *bp(Box *b, s32 i) { return (V *)(i * 12 + (u32)b + 0x2C); }
static inline u8 inward(s32 v) {
    u8 r = 0;
    if (v != 0 && (D_800DA5C4 == 0 ? v < 0 : v > 0)) r = 1;
    return r;
}

static inline u8 test(void) { if (D_800DA5C0->flags & 0x100) return car_check_two_sided_wall(); return car_check_one_sided_wall(); }
static inline u8 test2(void) { return (D_800DA5C0->flags & 0x100) ? car_check_two_sided_wall() : car_check_one_sided_wall(); }

u8 car_hit_wall(s8 arg0) {
    V a, b, c, e, m[3], q;
    s32 d, i, v, k, n;
    u8 ret, ok, f;
    s32 r;
    V *p;
    s32 *t;

    d = 0;
    if (D_800DA5C0->flags & 0x100) ok = car_check_two_sided_wall(); else ok = car_check_one_sided_wall();
    ret = 0;
    if (ok) {
        if (!(D_800DA5C0->flags & 0x100)) ret = car_check_wall_ends(arg0);
        car_build_collision_box(D_800DA5BC, D_800DA5B8->r, &D_800DA5B8->pos, D_800DA5B8->x244);
        car_find_corners_past_wall();
        ok = 0;
        if (D_800DA5C5 != 0 && D_800DA5C6 != 0) {
            if (D_800DA5C4 == 0) {
                d = -0x27100000;
                for (i = 0; i < D_800DA5C5; i++) {
                    if (D_800DA5CC[D_800DA5DC[i]] > d) { d = D_800DA5CC[D_800DA5DC[i]]; D_800DA5E4 = D_800DA5DC[i]; D_800DA5E8 = D_800DA5C0;}
                }
            } else {
                d = 0x27100000;
                for (i = 0; i < D_800DA5C6; i++) {
                    if (D_800DA5CC[D_800DA5E0[i]] < d) { d = D_800DA5CC[D_800DA5E0[i]]; D_800DA5E4 = D_800DA5E0[i]; D_800DA5E8 = D_800DA5C0;}
                }
            }
            ok = 1;
        } else if (D_800DA5C5 != 0 || D_800DA5C6 != 0) {
            if (D_800DA5C7 != 4 || D_800DA5C4 != 0) {
                if (D_800DA5C8 == 4 && D_800DA5C4 != 0) {
                d = 0x27100000;
                for (i = 0; i < 4; i++) {
                    if (D_800DA5CC[i] < d) {
                        d = D_800DA5CC[i];
                        D_800DA5E4 = i;
                        D_800DA5E8 = D_800DA5C0;
                    }
                }
                ok = 1;
                }
            } else {
                d = -0x27100000;
                for (i = 0; i < 4; i++) {
                    if (D_800DA5CC[i] > d) {
                        d = D_800DA5CC[i];
                        D_800DA5E4 = i;
                        D_800DA5E8 = D_800DA5C0;
                    }
                }
                ok = 1;
            } 
        }
        if (ok) {
            if (d != 0 && (D_800DA5C4 == 0 ? d > 0 : d < 0)) {
                math_scale_vector(&c, &D_800DA62C, d);
                D_800DA5B8->pos.x += c.x;
                D_800DA5B8->pos.y += c.y;
                D_800DA5B8->pos.z += c.z;
                for (i = 0; i < 8; i++) {
                    cp(D_800DA5B8, i)->x += c.x;
                    cp(D_800DA5B8, i)->y += c.y;
                    cp(D_800DA5B8, i)->z += c.z;
                }
                for (i = 0; i < 4; i++) {
                    bp(D_800DA5BC, i)->x += c.x;
                    bp(D_800DA5BC, i)->y += c.y;
                    bp(D_800DA5BC, i)->z += c.z;
                }
                car_start_push_chain(D_800DA5B8->id, -1, &c, 0);
            }
            v = math_dot_product(&D_800DA5B8->vel, &D_800DA62C);
            if (inward(v)) {
                math_scale_vector(&a, &D_800DA62C, v);
                e.x = D_800DA5B8->vel.x - a.x;
                e.y = D_800DA5B8->vel.y - a.y;
                e.z = D_800DA5B8->vel.z - a.z;
                math_scale_vector(&e, &e, -math_mul_fixed(D_800D6EC0, D_800D6D38[arg0]));
                math_scale_vector(&b, &a, -D_800D6CD0[arg0]);
                a.x = b.x - a.x;
                a.y = b.y - a.y;
                a.z = b.z - a.z;
                a.x += e.x;
                a.y += e.y;
                a.z += e.z;
                car_apply_hit(&a, &D_800DA5BC->p[D_800DA5E4], 0);
                v = math_vector_length(&a);
                if (D_800DA639 == 0 || v > D_800DA63C) {
                    D_800DA639 = 1;
                    D_800DA63C = v;
                    D_800DA66C = a;
                    D_800DA678 = 0;
                    D_800DA64C = D_800DA60C;
                    D_800DA65C = D_800DA62C;
                }
            }
            math_scale_vector(&m[0], &D_800DA62C, math_dot_product(&D_800DA5B8->vel, &D_800DA62C));
            m[0].x = D_800DA5B8->vel.x - m[0].x;
            m[0].y = D_800DA5B8->vel.y - m[0].y;
            m[0].z = D_800DA5B8->vel.z - m[0].z;
            if (arg0 == 2 || arg0 == 14 || arg0 == 15 || arg0 == 18) {
                k = math_vector_length(&m[0]);
                if (k > 0x8000) {
                    math_divide_vector(&m[0], &m[0], -k);
                    math_cross_product(&m[1], &m[0], &D_800DA62C);
                    math_divide_vector(&m[1], &m[1], math_vector_length(&m[1]));
                    m[2] = D_800DA62C;
                    q.x = bp(D_800DA5BC, D_800DA5E4)->x - D_800DA5B8->pos.x;
                    q.y = bp(D_800DA5BC, D_800DA5E4)->y - D_800DA5B8->pos.y;
                    q.z = bp(D_800DA5BC, D_800DA5E4)->z - D_800DA5B8->pos.z;
                    q.y = 0;
                    math_scale_vector(&q, &q, 0xCCCC);
                    if (k > 0x10000) k = 0x10000;
                    if (D_800DA5B8->xAF5 == 0) gfx_spawn_impact_particles(k, &q, D_800DA5B8, m, 0x90000, 0x6666);
                }
            }
            return 1;
        }
    }
    return ret;
}
