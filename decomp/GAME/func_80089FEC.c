/* car_reset_to_road - Puts a car back on the road at the last route point it reached, moving further back if another car is in the way or that stretch is not allowed, and restarts its co-driver and camera. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 p0[0x2A4]; V unk2A4; u8 p1[0x6C]; V unk31C; u8 p2[0x6FC]; s32 unkA24, unkA28; u8 p3[0xEB]; u8 unkB17; } C;
typedef struct { s32 a, b, flags; } R;
extern C *D_800DB1CC;
u8 race_get_view_count(void);
void gfx_clear_particles(void);
void cam_snap_to_car(u8);
void snd_restart_codriver_at_car(u8);
C *car_get(u8);
s32 trk_get_car_route_point(void *);
s32 trk_get_route_point_count(void);
R *trk_get_route_point(s32);
u8 trk_is_loop_stage(void);
void trk_get_route_direction(s32, V *);
void trk_get_route_point_position(s32, V *);
u8 car_is_reset_spot_taken(s32);
void car_place_standing_still(V *, V *);

void car_reset_to_road(u8 arg0) {
    V a, b;
    s32 n;
    R *p, *q;

    D_800DB1CC = car_get(arg0);
    n = trk_get_car_route_point(D_800DB1CC);
    p = trk_get_route_point(n);
    if (p != 0) {
        for (;;) {
            if (car_is_reset_spot_taken(n)) {
                n--;
                if (n < 0) {
                    if (trk_is_loop_stage()) {
                        n += trk_get_route_point_count();
                    } else {
                        n = 0;
                    }
                }
                continue;
            }
        if (p->flags & 2) {
            n--;
            do {
                q = trk_get_route_point(n);
                n--;
            } while (q->flags & 2);
        }
            break;
        }
        trk_get_route_direction(n, &b);
        trk_get_route_point_position(n, &a);
    } else {
        a = D_800DB1CC->unk2A4;
        b = D_800DB1CC->unk31C;
    }
    car_place_standing_still(&a, &b);
    snd_restart_codriver_at_car(arg0);
    gfx_clear_particles();
    if (arg0 < race_get_view_count()) {
        cam_snap_to_car(arg0);
    }
    D_800DB1CC->unkB17 = 0;
    D_800DB1CC->unkA24 = 0;
    D_800DB1CC->unkA28 = 0;
}
