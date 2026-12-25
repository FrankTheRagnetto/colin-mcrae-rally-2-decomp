/* trk_find_car_start_route_point - On loop stages, finds the route point closest to where a car starts and makes it the car's starting point on the route. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { s32 x, y, z, pad; } V;
typedef struct { u8 p[0x2A4]; V pos; u8 q[0xABA - 0x2B4]; s8 id; } C;
typedef struct { u32 a, b; u8 p[0x10]; } K;
extern u8 D_800E2BA8;
extern u32 D_800E2BAC;
extern K D_800E2C00[];
s32 math_vector_length(V *);
void trk_get_route_point_position(s32, V *);

void trk_find_car_start_route_point(C *arg0) {
    V d;
    V p;
    s32 best = 0x7D000000;
    u32 r = 0;
    u32 i;
    s32 n;

    if (D_800E2BA8 != 0) {
        for (i = 0; i < D_800E2BAC; i++) {
            trk_get_route_point_position(i, &p);
            d.x = p.x - arg0->pos.x;
            d.y = p.y - arg0->pos.y;
            d.z = p.z - arg0->pos.z;
            d.y = 0;
            if (ABS(d.x) < 0x640000 && ABS(d.z) < 0x640000) {
                n = math_vector_length(&d);
                if (n < best) {
                    best = n;
                    r = i;
                }
            }
        }
        if (best != 0x7D000000) {
            D_800E2C00[arg0->id].a = r;
            D_800E2C00[arg0->id].b = r;
        }
    }
}
