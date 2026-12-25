/* car_is_reset_spot_taken - Checks whether another car is standing on the spot of the road where this car is about to be put back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 p0[0x2A4]; V pos; u8 p1[0x70C - 0x2B0]; s32 rad; u8 p2[0xABA - 0x710]; s8 id; } Car;
extern V D_800DB138;
extern V D_800DB148;
extern s32 D_800DB154;
extern s32 D_800DB158;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);
void math_divide_vector(V *, V *, s32);
s32 math_vector_length(V *);
Car *car_get(s32);
s16 car_get_count(void);
s16 *car_get_active_list(void);
u8 trk_is_loop_stage(void);
void trk_get_route_point_position(s32, V *);
u8 race_cars_can_collide(void);
#define ABS(v) ((v) < 0 ? -(v) : (v))
#define BIG(a, b, c) (ABS(a) > ABS(b) && ABS(a) > ABS(c) ? (a) : ABS(b) > ABS(a) && ABS(b) > ABS(c) ? (b) : (c))
#define D D_800DB148

s32 car_is_reset_spot_taken(s32 arg0) {
    u8 hit = 0;
    s16 i, n;
    s16 *list;
    Car *c;

    if (arg0 == 0 && !trk_is_loop_stage()) return 0;
    list = car_get_active_list();
    n = car_get_count();
    trk_get_route_point_position(arg0, &D_800DB138);
    for (i = 0; i < n; i++) {
        c = car_get(list[i]);
        if (c->id != D_800DB1CC->id && race_cars_can_collide()) {
            D.x = D_800DB138.x - c->pos.x;
            D.y = D_800DB138.y - c->pos.y;
            D.z = D_800DB138.z - c->pos.z;
            { s32 m = BIG(D.x, D.y, D.z); if (m < 0) D_800DB154 = -m; else D_800DB154 = m; }
            if (D_800DB154 != 0) math_divide_vector(&D, &D, D_800DB154);
            D_800DB158 = math_vector_length(&D);
            D_800DB158 = math_mul_fixed(D_800DB158, D_800DB154);
            if (D_800DB158 < D_800DB1CC->rad + c->rad) {
                hit = 1;
                i = n;
            }
        }
    }
    return hit;
}
