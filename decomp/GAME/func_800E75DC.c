/* ai_aim_at_player - With the shooting cheat on, checks whether the first player's car is just ahead and in the rival's sights, and decides to fire. */
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 a[0x2A4]; s32 x, y, z; u8 b[0x31C - 0x2B0]; s32 dx, dy, dz; } Car;
typedef struct { u8 a[0x1B4]; s8 on[6]; } W;
extern Car *D_800DE5D0[];
extern W D_800E71F0;
s32 trk_get_car_route_point(void *);
s32 trk_get_route_point_count(void);
s32 math_get_direction_angle(s32, s32);
s32 math_wrap_degrees(s32);

void ai_aim_at_player(s32 arg0, s32 arg1) {
    Car *c[2];
    s32 z, x, ang, n, d;
    W *w = (W *)(arg0 + (u32)&D_800E71F0);

    w->on[0] = 1;
    c[0] = D_800DE5D0[0];
    c[1] = D_800DE5D0[arg0];
    z = c[1]->z;
    x = c[1]->x;
    ang = math_get_direction_angle(c[1]->dz, c[1]->dx);
    n = trk_get_route_point_count();
    d = trk_get_car_route_point(c[0]) - arg1;
    if (d < -100)
        d += n;
    if ((u32)d >= 8) {
        w->on[0] = 0;
        return;
    }
    d = math_wrap_degrees(ang - math_get_direction_angle(c[0]->z - z, c[0]->x - x));
    if (d < -0xA0000 || d > 0xA0000)
        w->on[0] = 0;
}
