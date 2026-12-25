/* car_read_player_pad - Turns what a player presses on the controller into the car's steering, throttle, brake, handbrake and gear requests, and handles the change-view and look-back buttons. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u16 D_800D704C;
extern u16 D_800D704E;
extern u16 D_800D7050;
extern u16 D_800D7052;
extern u16 D_800D7054;
extern u16 D_800D7056;
extern u16 D_800D7058;
extern u16 D_800D705A;
extern u8 D_800D705E;
extern u8 D_800D705F;
extern u8 D_800D7060;
typedef struct { u8 id; u8 pad[7]; } Ent;
typedef struct { s32 f0; Ent *e; } Menu;
typedef struct { s32 v, w; } Ax;
typedef struct { s32 type, held, hit; s32 fC, f10, f14; Ax ax[4]; } Pad;
typedef struct { s32 f0, f4; } Cfg;
typedef struct {
    u8 p0[0x1B0]; u8 f1B0, f1B1, f1B2, f1B3; s8 f1B4; u8 f1B5; u8 p1[0xAFB - 0x1B6];
    u8 fAFB, fAFC, fAFD, fAFE, fAFF, fB00;
} Car;
extern Car *D_800DE430;
Cfg *pad_get_settings(s32);
u8 race_is_cheat_on(s32);
u8 race_get_view_count(void);
Pad *pad_get_state(s32);
u8 replay_is_playing(u8);
u8 race_is_shared_results_stage(void);
Menu *race_get_state_table(void);
s32 cam_get_view_kind(s32);
u8 menu_is_results_top_page(void);
#define C D_800DE430

static inline s32 is1(void) {
    return race_is_shared_results_stage() != 0;
}

void car_read_player_pad(s32 arg0, s32 arg1) {
    Pad *pad;
    s32 x, y, z, w, ax0, ay, az;
    Ax *ax;
    u8 n, v8, v;
    s8 v9;
    s32 m;

    if (arg0 < race_get_view_count()) {
        pad_load_button_layout(arg0);
        pad = pad_get_state(arg1);
        if (race_get_state_table()->e[arg0].id != 8 || menu_is_results_top_page()) {
            if (race_get_state_table()->e[arg0].id == 8) {
 m = (u8)is1();
 } else {
 m = (u8)arg0;
 }
            if (cam_get_view_kind(m) != 10 && cam_get_view_kind(m) != 7 && (pad_get_state(arg0)->hit & D_800D705A)) {
                cam_switch_to_next_view(arg0);
            }
        }
        if (!replay_is_playing(arg0)) {
            if (!(pad_get_state(arg0)->hit & D_800D705A) && cam_get_view_kind((u8)arg0) != 8) {
                cam_handle_look_back(pad->held, arg0);
            }
            if (pad->type == 2 || pad->type == 4) {
                Cfg *cfg = pad_get_settings(arg1);
                if (pad->type == 2) {
                    if (!(cfg->f4 & 0x20)) {
                        x = D_800D705E ? 0 : -1;
                        y = D_800D705F ? 3 : -1;
                        z = D_800D7060 ? 3 : -1;
                    } else {
                        x = D_800D705E ? 2 : -1;
                        y = D_800D705F ? 1 : -1;
                        z = D_800D7060 ? 1 : -1;
                    }
                } else {
                    y = 1;
                    x = 0;
                    z = 2;
                }
                ax = pad->ax;
                if (x != -1) {
                    Ax *px;
                    C->fAFB = 1;
                    px = &ax[x];
                    ax0 = px->v;
                    if (ax0 < 0) ax0 = -ax0;
                    v = math_mul_fixed(ax0, 0x3F0000) >> 0x10;
                    if (px->v < 0) {
                        C->f1B0 = v;
                    } else {
                        C->f1B1 = v;
                    }
                } else if (pad->held & D_800D704C) {
                    C->f1B0 = 0x3F;
                } else if (pad->held & D_800D704E) {
                    C->f1B1 = 0x3F;
                }
                if (y != -1) {
                    Ax *py;
                    C->fAFC = 1;
                    py = &ax[y];
                    ay = py->v;
                    if (ay < 0) ay = -ay;
                    v = math_mul_fixed(ay, 0x3F0000) >> 0x10;
                    if (py->v > 0 && z == y) {
                        C->fAFD = 1;
                        C->f1B3 = v;
                    } else {
                        C->f1B2 = v;
                    }
                } else {
                    C->fAFC = 0;
                    if (pad->held & D_800D7050) {
                        C->f1B2 = 0x3F;
                    }
                }
                if (z != -1) {
                    if (z != y) {
                        Ax *pz;
                        C->fAFD = 1;
                        pz = &ax[z];
                        az = pz->v;
                        if (az < 0) az = -az;
                        v = math_mul_fixed(az, 0x3F0000) >> 0x10;
                        if (pz->v > 0) {
                            C->f1B3 = v;
                        }
                    }
                } else {
                    C->fAFD = 0;
                    if (pad->held & D_800D7052) {
                        C->f1B3 = 0x3F;
                    }
                }
            } else {
                C->fAFD = C->fAFB = C->fAFC = 0;
                if (pad->held & D_800D7050) {
                    C->f1B2 = 0x3F;
                }
                if (pad->held & D_800D7052) {
                    C->f1B3 = 0x3F;
                }
                if (pad->held & D_800D704C) {
                    C->f1B0 = 0x3F;
                } else if (pad->held & D_800D704E) {
                    C->f1B1 = 0x3F;
                }
            }
            if (pad->held & D_800D7054) {
                C->f1B5 = 1;
            }
            if (C->fB00 != 0) {
                if (pad->hit & D_800D7056) {
                    C->f1B4 = 1;
                }
                if (pad->hit & D_800D7058) {
                    C->f1B4 = -1;
                }
            }
        }
        if (race_is_cheat_on(2)) {
            n = C->f1B0;
            C->f1B0 = C->f1B1;
            C->f1B1 = n;
        }
    }
}
