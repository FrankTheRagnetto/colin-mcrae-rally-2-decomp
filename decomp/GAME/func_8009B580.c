/* car_collide_box_with_box - Tests whether two upright collision boxes overlap, notes which corners touch and on which side, and separates them. Used for car against car and car against box-shaped scenery. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 p[0x2C]; V3 v; } Off;
typedef struct {
    s32 hx;
    s32 hz;
    s32 top;
    s32 bot;
    V3 ax;
    V3 az;
    u8 p0[0x4];
    V3 pt[4];
    u8 p1[0x34];
    V3 *pos;
} Box;
extern V3 D_800DBBC0;
extern V3 D_800DBBCC;
extern s8 D_800DBC08[];
extern s8 D_800DBC0C[];
extern s8 D_800DE02C[];
extern s8 D_800DE030;
extern s8 D_800DE040[];
extern s8 D_800DE044;
s32 math_div_fixed(s32, s32);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_vector_length(V3 *);
u8 car_find_crossed_boxes_depth(Box *, Box *, V3 *, s32 *);
void car_push_boxes_apart(Box *, Box *, V3 *, s32, s32);
#define TEST(O) O->hx >= ABS(p) && O->hz >= ABS(q)
#define FX(O) tx = math_div_fixed(O->hx - p, nx); fx = 1;
#define FZ(O) tz = math_div_fixed(O->hz - q, nz); fz = 1;
#define SIDE(O, Q, num, side, which) \
    for (i = 0; i < 4; i++) { \
        v = &((Off *)((V3 *)Q + i))->v; \
        d.x = v->x - O->pos->x; \
        d.y = v->y - O->pos->y; \
        d.z = v->z - O->pos->z; \
        d.y = 0; \
        p = math_dot_product(&d, &O->ax); \
        q = math_dot_product(&d, &O->az); \
        if (TEST(O)) { \
        fz = 0; \
        fx = 0; \
        best = 0x7D000000; \
        if (nx > 0x41) { \
            FX(O) \
        } else if (nx < -0x41) { \
            tx = math_div_fixed(ABS(-O->hx - p), -nx); \
            fx = 1; \
        } \
        if (nz > 0x41) { \
            FZ(O) \
        } else if (nz < -0x41) { \
            tz = math_div_fixed(ABS(-O->hz - q), -nz); \
            fz = 1; \
        } \
        if (fx && tx < best) { \
            best = tx; \
            side[num] = 0; \
        } \
        if (fz && tz < best) { \
            best = tz; \
            side[num] = 2; \
        } \
        if (depth < best && (fz || fx)) depth = best; \
        hit = 1; \
        any = 1; \
        which[num] = i; \
        num++; \
        } \
    }
#define ABS(v) ((v) < 0 ? -(v) : (v))

s32 car_collide_box_with_box(Box *a, Box *b, V3 *pos, s32 arg3) {
    V3 d, n, m;
    V3 *v;
    s32 depth, tx = 0, tz = 0;
    s32 i, p, q, nx, nz, best;
    u8 any, hit, fx, fz;

    if (a->top < b->bot || b->top < a->bot) return 0;
    D_800DBBC0.x = 0;
    D_800DBBC0.y = 0;
    D_800DBBC0.z = 0;
    D_800DBBCC.x = 0;
    D_800DBBCC.y = 0;
    D_800DBBCC.z = 0;
    any = 0;
    hit = 0;
    D_800DE030 = 0;
    D_800DE044 = 0;
    d.x = b->pos->x - pos->x;
    d.y = b->pos->y - pos->y;
    d.z = b->pos->z - pos->z;
    d.y = 0;
    math_divide_vector(&n, &d, math_vector_length(&d));
    nx = math_dot_product(&n, &a->ax);
    nz = math_dot_product(&n, &a->az);
    depth = 0;
    SIDE(a, b, D_800DE030, D_800DBC08, D_800DE02C)
    if (hit) car_push_boxes_apart(a, b, &n, depth, arg3);
    hit = 0;
    math_scale_vector(&m, &n, 0xFFFF0000);
    nx = math_dot_product(&m, &b->ax);
    nz = math_dot_product(&m, &b->az);
    depth = 0;
    SIDE(b, a, D_800DE044, D_800DBC0C, D_800DE040)
    if (hit) car_push_boxes_apart(a, b, &n, depth, arg3);
    if (!any) {
        any = car_find_crossed_boxes_depth(a, b, &n, &depth);
        if (any) car_push_boxes_apart(a, b, &n, depth, arg3);
    }
    return any;
}
