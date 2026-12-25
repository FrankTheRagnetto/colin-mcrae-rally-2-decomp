/* snd_load_engine_sounds - Loads the engine sounds of the first player's car from the disc and gets them ready; a second car on screen shares the same sounds. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:3; u32 state:7; u32 b:22; } St;
extern St D_8004C660;
extern u8 D_80054B6C[];
extern u8 D_8005BAF4[];
extern s32 D_800D79C0[];
extern s32 D_800E1CF4;
u8 race_get_view_count(void);
u8 race_is_super_special_stage(void);
u8 race_get_current_turn(void);
u8 car_get_rival_car();
u8 race_get_player_car(u8);
s32 car_get_base_model(u8);

void snd_load_engine_sounds(void) {
    s32 i;
    s32 extra;
    s32 r;

    loading_get_wavs_folder();
    if (race_get_view_count() == 1 && race_is_super_special_stage() && D_8004C660.state != 3) {
        extra = 1;
    } else {
        extra = 0;
    }
    for (i = 0; i < race_get_view_count() + extra; i++) {
        if (extra && i > 0) {
            r = car_get_base_model(car_get_rival_car(ai_get_head_to_head_rival(race_get_current_turn())));
        } else {
            r = car_get_base_model(race_get_player_car(race_get_current_turn() + i));
        }
        if (i == 0) {
            sprintf(D_80054B6C, D_8005BAF4, loading_get_sounds_folder(), D_800D79C0[r]);
            D_800E1CF4 = cd_load_file(D_80054B6C);
            snd_install_bank(D_800E1CF4, 1);
        }
    }
    snd_reset_engine_sounds();
}
