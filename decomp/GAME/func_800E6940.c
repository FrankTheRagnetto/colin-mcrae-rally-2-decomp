/* ai_find_car_to_ram - With one of the bonus cheats on, looks for a car right alongside the rival, facing the same way, and says which side it is on so the rival steers into it. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x2A4]; s32 x2A4, x2A8, x2AC; u8 pad2B0[0x6C]; s32 x31C, x320, x324; } Car;
typedef struct { u8 kind; u8 pad[15]; } Seg;
typedef struct { s8 x0, n; } Cfg;
extern Car *D_800DE5D0[];
extern Seg *D_800E71EC;
extern Cfg D_800E73AC;
s32 math_mul_fixed(s32, s32);
s32 trk_get_car_route_point(Car *);
s32 trk_get_route_point_count(void);
s32 math_get_direction_angle(s32, s32);
s32 math_wrap_degrees(s32);

u8 ai_find_car_to_ram(s32 arg0, u8 *arg1, s32 *arg2, s8 *arg3) {
    s32 ok[6];
    Car *car[6];
    s32 seg[6];
    s32 dist[6];
    s32 i, n, z, x, my, d, dz, dx, dir, a;

    for (i = 0; i < 6; i++) {
        ok[i] = 1;
        *arg3 = 0;
        car[i] = D_800DE5D0[i];
    }
    n = trk_get_route_point_count();
    z = car[arg0]->x2AC;
    x = car[arg0]->x2A4;
    ok[arg0] = 0;
    *arg2 = 0;
    my = trk_get_car_route_point(car[arg0]);
    for (i = 0; i < D_800E73AC.n; i++) {
        if (ok[i]) {
            seg[i] = trk_get_car_route_point(car[i]);
            d = seg[i] - my;
            if (d < 0 || d > 5) {
                if (d < -100) {
                    d += n;
                }
                if (d < 1 || d > 5) {
                    ok[i] = 0;
                }
            }
        }
    }
    for (i = 0; i < D_800E73AC.n; i++) {
        if (ok[i]) {
            dz = car[i]->x2AC - z;
            dx = car[i]->x2A4 - x;
            dist[i] = math_mul_fixed(dz, dz) + math_mul_fixed(dx, dx);
            if (dist[i] > 0x90000) {
                ok[i] = 0;
            }
        }
    }
    dir = math_get_direction_angle(car[arg0]->x324, car[arg0]->x31C);
    for (i = 0; i < D_800E73AC.n; i++) {
        if (ok[i]) {
            d = math_wrap_degrees(dir - math_get_direction_angle(car[i]->x324, car[i]->x31C));
            if (d < -0x140000 || d > 0x140000) {
                ok[i] = 0;
            }
        }
    }
    for (i = 0; i < D_800E73AC.n; i++) {
        if (ok[i]) {
            a = math_wrap_degrees(math_get_direction_angle(car[i]->x2AC - z, car[i]->x2A4 - x) - dir);
            ok[i] = 0;
            if (a > 0x500000 && a < 0x780000) {
                *arg3 = 1;
            }
            if (a < -0x500000 && a > -0x780000) {
                *arg3 = -1;
            }
        }
    }
    for (i = 0; i < D_800E73AC.n; i++) {
        arg1[i] = ok[i];
        *arg2 += ok[i];
    }
    return D_800E71EC[my].kind;
}
