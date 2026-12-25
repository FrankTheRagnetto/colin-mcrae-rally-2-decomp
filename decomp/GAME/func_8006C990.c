/* race_update_results_state - Runs the end-of-stage screen: keeps the replay of the run playing behind the menu, fading out and starting it again each time it ends. After a special final scene it sets off fireworks instead. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800D6BC4;
extern s8 D_800DA2B4;
extern u8 D_800DA2E0[];
extern u8 *D_800DA320;
void replay_restart_after_fade(u8);
u8 race_get_view_count(void);
u8 race_is_championship_finale(void);
u8 replay_is_playing(u8);
u8 cam_get_watched_car(u8);
void pad_disable_vibration(void);
void menu_advance_finale_caption(void);
typedef struct { u8 id; u8 pad[7]; } Ent;
typedef struct { s32 f0; Ent *e; } Menu;

void race_update_results_state(Menu *arg0, u8 arg1) {
    u8 i;
    u8 ok;

    if (arg1 == 0) {
        ok = 1;
        pad_disable_vibration();
        if (race_is_championship_finale() && (D_800DA320 != NULL)) {
            if (D_800D6BC4 == 0) {
                if (D_800DA320[1] != 0) goto end;
                cam_change_view(0, 7, 0xFFFF, cam_get_watched_car(0), 0);
                D_800D6BC4 = 1;
                replay_stop_playback(D_800DA320);
                replay_start_playback(D_800DA320, 0, 0, 0);
            }
            if (D_800DA320[1] == 0) {
                gfx_launch_random_firework();
                menu_advance_finale_caption();
            }
        } else {
            for (i = 0; i < race_get_view_count(); i++) {
                if (replay_is_playing(i)) {
                    ok = 0;
                }
            }
            if (ok) {
                for (i = 0; i < race_get_view_count(); i++) {
                    s32 k = 3;
                    if (D_800DA2E0[i] != 0) {
                        k = 2;
                        D_800DA2E0[i] = 0;
                    }
                    gfx_start_screen_fade(i, 0xF0000, replay_restart_after_fade, k, 0, 0);
                }
            }
        }
end:
        race_run_tick(arg0->e[arg1].id, 1);
        D_800DA2B4 = 1;
    }
}
