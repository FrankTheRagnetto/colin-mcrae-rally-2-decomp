/* ai_drive_finished_player_car - In arcade races with rivals, takes over a player's car once the race is over and drives it gently along the route: steers, speeds up when slow, brakes when fast. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 dist; s32 p0[6]; s32 side; s32 p1[5]; s32 rel; s32 ang; s32 p2[6]; s32 cur; s32 p3[18]; } Info;
typedef struct { u8 p[0x1B0]; u8 k[4]; u8 x1B4; u8 x1B5; } Car;
extern Car *D_800DE5D0[];
u32 trk_get_total_route_points(void);
u16 trk_get_car_reached_route_point(Car *);
void ai_measure_road_ahead(Car *, s32, Info *, s32);

s32 ai_drive_finished_player_car(s32 arg0, s32 arg1) {
    Info in;
    s32 k[5];
    Car *c = D_800DE5D0[arg0];
    s32 i, n, d;

    n = trk_get_car_reached_route_point(c);
    if (trk_get_total_route_points() < (u32)(n + 5)) {
        return 0;
    }
    in.cur = n;
    ai_measure_road_ahead(c, 0x342, &in, 0);
    for (i = 4; i >= 0; i--) {
        k[i] = 0;
    }
    if (in.dist < 0x320000) k[2] = 0x3F;
    if (in.dist > 0x460000) k[3] = 0x3F;
    if (in.side > 0x50000) k[1] = 0x3F;
    if (in.side < -0x50000) k[0] = 0x3F;
    d = 0;
    if (in.rel < 0) { if (in.ang > 0x5A0000) d = 4; if (in.ang < -0x5A0000) d = 2; } else { if (in.ang > 0x5A0000) d = 4; if (in.ang < -0x5A0000) d = 2; }
    if (d != 0) {
        switch (d) {
        case 1: k[1] = 0x3F; k[2] = 0x3F; break;
        case 2: k[1] = 0x3F; k[3] = 0x3F; break;
        case 3: k[0] = 0x3F; k[2] = 0x3F; break;
        case 4: k[0] = 0x3F; k[3] = 0x3F; break;
        case 5: k[0] = 0x3F; k[2] = 0; k[3] = 0x3F; break;
        case 6: k[1] = 0x3F; k[2] = 0; k[3] = 0x3F; break;
        case 7: k[0] = 0x3F; break;
        case 8: k[1] = 0x3F; break;
        }
        if (in.dist >= 0x190000) k[2] = 0;
    }
    if (arg1 == 0) {
        c->k[0] = 0;
        c->k[1] = 0;
        c->k[2] = 0;
        c->k[3] = 0;
        c->x1B5 = 0;
        if (k[0] > 0) c->k[0] = 0x3F;
        if (k[1] > 0) c->k[1] = 0x3F;
        if (k[2] > 0) c->k[2] = 0x3F;
        if (k[3] > 0) c->k[3] = 0x3F;
        if (k[4] > 0) c->x1B5 = 1;
    }
    return 1;
}
