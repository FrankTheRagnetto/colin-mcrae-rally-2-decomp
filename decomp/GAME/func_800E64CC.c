/* ai_avoid_slow_car - Looks for a slow car just ahead in the rival's path and says which way to steer round it, also braking when the rival is going fast. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 pad0[0x2A4]; V pos; u8 pad2B0[0x6C]; V dir; u8 p328[0x404]; s32 f72C; } Car;
typedef struct { s32 speed, f4, f8, fC, ang; } Drv;
extern s16 D_80013140[];
extern Car *D_800DE5D0[];
extern s8 D_800E73AC[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 func_8003E284(s32);
s32 trk_get_car_route_point(Car *);
s32 trk_get_route_point_count(void);
void trk_get_route_point_position(s32, V *);
s32 math_get_direction_angle(s32, s32);
s32 math_wrap_degrees(s32);

s32 ai_avoid_slow_car(s32 arg0, s32 *arg1, s32 arg2, Drv *arg3) {
    s32 st[6];
    Car *car[6];
    s32 rel[6];
    s32 lim[6];
    V p;
    s32 i, x, len, z, d, a, b, w, t, n, ang;

    *arg1 = 0;
    for (i = 0; i < 6; i++) {
        st[i] = 0;
        car[i] = D_800DE5D0[i];
    }
    len = trk_get_route_point_count();
    z = car[arg0]->pos.z;
    x = car[arg0]->pos.x;
    ang = arg3->ang;
    for (i = 0; i < D_800E73AC[0]; i++) {
        if (i != arg0) { if (car[i]->f72C <= 0xC7FF) st[i] = 1; }
    }
    for (i = 0; i < D_800E73AC[0]; i++) {
        if (st[i] != 0) {
            t = math_wrap_degrees(ang - math_get_direction_angle(car[i]->dir.z, car[i]->dir.x));
            if (t >= -0x5A0000 && t <= 0x5A0000) {
                lim[i] = 5;
            } else {
                lim[i] = 10;
            }
        }
    }
    for (i = 0; i < D_800E73AC[0]; i++) {
        if (st[i] != 0) {
            rel[i] = trk_get_car_route_point(car[i]);
            n = rel[i] - arg2;
            if (n < -100) {
                n += len;
            }
            if (n < 0 || n > lim[i]) {
                st[i] = 0;
            }
        }
    }
    for (i = 0; i < D_800E73AC[0]; i++) {
        if (st[i] != 0) {
            s32 dz, dx, e;

            dz = car[i]->pos.z - z;
            dx = car[i]->pos.x - x;
            d = func_8003E284(math_mul_fixed(dz, dz) + math_mul_fixed(dx, dx)) << 2;
            a = math_get_direction_angle(dz, dx);
            t = math_wrap_degrees(ang - a);
            if (t >= -0x2D0000 && t <= 0x2D0000) {
                w = math_div_fixed(d - 0x70000, 0x70000) + 0x20000;
                if (w > 0x50000) {
                    w = 0x50000;
                }
                if (w < 0) {
                    w = 0;
                }
                e = math_mul_fixed(d, D_80013140[(t / 360 >> 4) & 0xFFF] << 2);
                n = arg2 + 5;
                if (n - len >= 0) {
                    n -= len;
                }
                trk_get_route_point_position(n, &p);
                b = math_get_direction_angle(p.z - z, p.x - x);
                math_wrap_degrees(ang - b);
                if (e <= w && e >= -w) {
                    if (math_wrap_degrees(a - b) >= 0) {
                        if (arg3->speed > 0x320000) {
                            st[i] = 3;
                        } else {
                            st[i] = 1;
                        }
                    } else {
                        if (arg3->speed > 0x320000) {
                            st[i] = 4;
                        } else {
                            st[i] = 2;
                        }
                    }
                    *arg1 = st[i];
                    return i;
                }
            }
            st[i] = 0;
        }
    }
    return -1;
}
