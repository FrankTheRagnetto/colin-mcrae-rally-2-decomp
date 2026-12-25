/* ai_drive_rival_car - Drives one rival car for one tick: looks at the road, lets a small trained neural network choose steering, throttle, brake and handbrake, then corrects for obstacles, spins and leaving the road. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 d0, d4, d8, dC, d10[9], d34, d38, d3C[6], d54, d58[3], d64, d68[4], d78, d7C[9]; s8 mode; s8 a1[6]; s8 a7[6]; s8 aD[7]; s32 b4[3]; } S;
typedef struct { s32 m[4][12]; S s; } G;
typedef struct { u8 pad[10]; s8 lo, padB[3], hi, padF; } Seg;
typedef struct { s32 p0; s32 *a[6]; s32 *b[68]; Seg *seg; } H;
typedef struct { u8 pad[0x1B0]; s8 k0, k1, k2, k3, k4, k5; } Car;
extern G D_800E71F0;
extern H D_800E70C0;
s32 trk_get_car_route_point(Car *);
void ai_pick_driving_style(s32, s32, s32, s32 *, s32 *);
void ai_measure_road_ahead(Car *, s32, S *, s32);
s8 ai_pick_recovery_move(S *);
u8 race_get_arcade_level(void);
u8 race_get_arcade_race(void);
void ai_avoid_slow_car(s32, s32 *, s32, S *);
u8 race_is_cheat_on(s32);
s8 ai_find_car_to_ram(s32, s8 *, s32 *, s8 *);
void ai_aim_at_player(s32, s32);
void ai_compute_rival_controls(s32, s32 *, S *);
s32 ai_wants_to_shoot(s32);

void ai_drive_rival_car(Car *c, s32 p, s32 quiet) {
    s32 in[5];
    s32 e, f, g, h;
    s8 m;
    s32 i, idx, t, a, b;

    g = 0;
    D_800E71F0.s.mode = 0;
    D_800E71F0.s.a7[p] = 0;
    h = 0;
    for (i = 4; i >= 0; i--) in[i] = 0;
    idx = *D_800E70C0.a[p];
    t = D_800E71F0.s.d54 = trk_get_car_route_point(c);
    ai_pick_driving_style(p, idx, t, &e, &f);
    *D_800E70C0.b[idx] |= ~3;
    ai_measure_road_ahead(c, *D_800E70C0.b[idx], &D_800E71F0.s, e);
    a = (D_800E70C0.seg[t].lo << 16) - D_800E71F0.s.d34;
    b = (D_800E70C0.seg[t].hi << 16) + D_800E71F0.s.d34;
    if (a < b) D_800E71F0.s.b4[p] = a;
    else D_800E71F0.s.b4[p] = b;
    D_800E71F0.s.mode = ai_pick_recovery_move(&D_800E71F0.s);
    if (race_get_arcade_level() == 2 && race_get_arcade_race() == 1 && (t >= 0xDE && t < 0xE4)) D_800E71F0.s.mode = 0;
    ai_avoid_slow_car(p, &g, t, &D_800E71F0.s);
    if (race_is_cheat_on(3)) {
        D_800E71F0.s.a7[p] = ai_find_car_to_ram(p, D_800E71F0.s.a1, &h, &D_800E71F0.s.aD[p]);
    }
    if (race_is_cheat_on(0)) ai_aim_at_player(p, t);
    if (D_800E71F0.s.mode == 0) {
        ai_compute_rival_controls(f, in, &D_800E71F0.s);
        if (g != 0) switch (g) {
        case 1: in[0] = 0; in[1] = 0x3F; break;
        case 2: in[0] = 0x3F; in[1] = 0; break;
        case 3: in[0] = 0; in[1] = 0x3F; in[3] = 0x3F; break;
        case 4: in[0] = 0x3F; in[1] = 0; in[3] = 0x3F; break;
        }
        if (D_800E71F0.s.aD[p] != -1) {
            if (D_800E71F0.s.aD[p] == 1 && D_800E71F0.s.d78 < 0x140000) {
                in[0] = 0x3F;
                in[1] = 0;
            }
        } else if (D_800E71F0.s.d78 > -0x140000) {
            in[0] = 0;
            in[1] = 0x3F;
        }
        if (D_800E71F0.s.dC < -0x7530 && D_800E71F0.s.d0 > 0xA0000) in[2] = 0;
        if (D_800E71F0.s.dC > 0x7530) in[3] = 0;
        if (D_800E71F0.s.d64 > -0xA0000 && D_800E71F0.s.d8 < -0x7D) in[0] = 0;
        if (D_800E71F0.s.d64 < 0xA0000 && D_800E71F0.s.d8 > 0x7D) in[1] = 0;
    } else {
        switch ((s8)(D_800E71F0.s.mode - 1)) {
        case 0: in[1] = 0x3F; in[2] = 0x3F; break;
        case 1: in[1] = 0x3F; in[3] = 0x3F; break;
        case 2: in[0] = 0x3F; in[2] = 0x3F; break;
        case 3: in[0] = 0x3F; in[3] = 0x3F; break;
        case 4: in[2] = 0x3F; break;
        case 5: in[3] = 0x3F; break;
        case 6: in[1] = 0x3F; break;
        case 7: in[0] = 0x3F; break;
        }
        if ((D_800E71F0.s.d38 > 0x2D0000 || D_800E71F0.s.d38 < -0x2D0000) && D_800E71F0.s.d0 >= 0x190000) {
            in[2] = 0;
            in[3] = 0;
        }
    }
    if (race_is_cheat_on(0) && ai_wants_to_shoot(p)) in[4] = 1;
    if (quiet == 0) {
        c->k0 = 0;
        c->k1 = 0;
        c->k2 = 0;
        c->k3 = 0;
        c->k5 = 0;
        if (in[0] > 0) c->k0 = 0x3F;
        if (in[1] > 0) c->k1 = 0x3F;
        if (in[2] > 0) c->k2 = 0x3F;
        if (in[3] > 0) c->k3 = 0x3F;
        if (in[4] > 0) c->k5 = 1;
    }
}
