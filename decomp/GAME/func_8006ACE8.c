/* replay_handle_camera_buttons - While a replay is showing, lets the player press L1 to switch between trackside and follow views, and R1 to jump to the next car. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 unk0; s32 unk4; s32 unk8; } Pad;
u8 replay_is_playing(u8);
Pad *pad_get_state();
u8 race_is_shared_results_stage(void);
u8 race_get_game_mode(void);
u8 cam_get_watched_car(u8);
u8 race_get_car_count(void);
u8 race_get_view_count(void);
s32 cam_get_view_kind(u8);
void cam_change_view(u8, s32, u16, u8, s32);
void cam_watch_car(u8, s32, u8, s32);
void gfx_set_car_visibility(u8, s32, s32, s32);

void replay_handle_camera_buttons(s32 arg0) {
    s32 pad;
    s32 i;
    s32 n;
    s32 r;
    u8 car;

    if (replay_is_playing(arg0)) {
        pad = pad_get_state(arg0)->unk8;
        if (race_is_shared_results_stage()) {
            if (pad & 0x400) {
                if (race_get_game_mode() != 2 && race_get_game_mode() != 1 && race_get_game_mode() != 2) {
                    r = cam_get_view_kind(1);
                    n = 7;
                    if (r == 7) {
                        n = 4;
                    }
                    cam_change_view(1, n, 0xFFFF, cam_get_watched_car(1), 0);
                    gfx_set_car_visibility(0, 1, 1, 1);
                    gfx_set_car_visibility(1, 1, 1, 1);
                }
            } else if (pad & 0x800) {
                if (race_get_game_mode() != 2 && race_get_game_mode() != 1 && race_get_game_mode() != 2) {
                    car = cam_get_watched_car(1) + 1;
                    if (car >= race_get_car_count()) {
                        car = 0;
                    }
                    cam_watch_car(1, 0, car, 0);
                    gfx_set_car_visibility(0, 1, 1, 1);
                    gfx_set_car_visibility(1, 1, 1, 1);
                }
            }
        } else if (pad & 0x400) {
            for (i = 0; i < race_get_car_count(); i++) {
                gfx_set_car_visibility(i, 0, 1, 1);
            }
            r = cam_get_view_kind(arg0);
            n = 7;
            if (r == 7) {
                n = 4;
            }
            cam_change_view(arg0, n, 0xFFFF, cam_get_watched_car(arg0), 0);
        } else if (pad & 0x800) {
            if (race_get_car_count() >= 2 && race_get_view_count() == 1) {
                car = cam_get_watched_car(0) + 1;
                if (car >= race_get_car_count()) {
                    car = 0;
                }
                cam_watch_car(0, 0, car, 0);
                for (i = 0; i < race_get_car_count(); i++) {
                    gfx_set_car_visibility(i, 0, 1, 1);
                }
            }
        }
    }
}
