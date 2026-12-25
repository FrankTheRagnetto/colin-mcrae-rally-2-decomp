/* car_find_ground_slope - Works out the slope of the ground under the car from the ground height below its four lowest corners. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V4;
typedef struct { s32 m[3][3]; } M3; //=24
typedef struct {
    u8 p0[0x244];
    V3 pt[8];
    u8 p1[0x78];
    M3 m;
    u8 p2[0x108];
    V3 up;
    u8 p3[0x43C];
    s32 ground[8];
    u8 p4[0x270];
} Car;
extern Car *D_800DB1CC;
void math_cross_product(V3 *, V3 *, V3 *);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_vector_length(V3 *);
#define ABS(v) ((v) < 0 ? -(v) : (v))
#define GET(a, b, c, d) \
    p[0].x = D_800DB1CC->pt[a].x; p[1].x = D_800DB1CC->pt[b].x; p[2].x = D_800DB1CC->pt[c].x; p[3].x = D_800DB1CC->pt[d].x; \
    p[0].y = D_800DB1CC->ground[a]; p[1].y = D_800DB1CC->ground[b]; p[2].y = D_800DB1CC->ground[c]; p[3].y = D_800DB1CC->ground[d]; \
    p[0].z = D_800DB1CC->pt[a].z; p[1].z = D_800DB1CC->pt[b].z; p[2].z = D_800DB1CC->pt[c].z; p[3].z = D_800DB1CC->pt[d].z;
#define SUB(d, a, b) d.x = a.x - b.x; d.y = a.y - b.y; d.z = a.z - b.z;
#define UP(n) if (n.y < 0) { n.x = -n.x; n.y = -n.y; n.z = -n.z; }

void car_find_ground_slope(void) {
    V4 p[4];
    V3 a, b, c, d, n;
    s32 x, y, z;

    x = ABS(D_800DB1CC->m.m[0][1]);
    y = ABS(D_800DB1CC->m.m[1][1]);
    z = ABS(D_800DB1CC->m.m[2][1]);
    if (y >= x && y >= z) {
        GET(0, 1, 2, 3)
    } else if (x >= y && x >= z) {
        GET(0, 1, 4, 5)
    } else {
        GET(0, 2, 4, 6)
    }
    SUB(a, p[1], p[0])
    SUB(b, p[2], p[0])
    math_cross_product(&n, &b, &a);
    UP(n)
    math_divide_vector(&D_800DB1CC->up, &n, math_vector_length(&n));
    SUB(c, p[1], p[3])
    SUB(d, p[2], p[3])
    math_cross_product(&n, &d, &c);
    UP(n)
    math_divide_vector(&n, &n, math_vector_length(&n));
    n.x += D_800DB1CC->up.x;
    n.y += D_800DB1CC->up.y;
    n.z += D_800DB1CC->up.z;
    math_divide_vector(&D_800DB1CC->up, &n, math_vector_length(&n));
}
