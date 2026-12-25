/* snd_load_race_speech - Loads the voice file for this race: the co-driver in the chosen language, the arcade voice when there are rivals, or the fireworks for the championship finale. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern u8 D_80054B6C[];
extern u8 D_8005B4C4[];
extern u8 D_8005B4D4[];
extern u8 D_8005B4E4[];
extern s32 D_800D6EC8;
extern s32 D_800D6EE0;
extern s32 D_800D6EE4[];
u8 race_is_championship_finale(void);
u8 race_has_rival_cars(void);
u8 text_get_language(void);

void snd_load_race_speech(void) {
    D_800D6EE0 = 0x100;
    if (race_is_championship_finale()) {
        sprintf(D_80054B6C, D_8005B4C4, loading_get_sounds_folder());
        snd_set_firework_sound_base(D_800D6EE0);
    } else if (race_has_rival_cars()) {
        sprintf(D_80054B6C, D_8005B4D4, loading_get_sounds_folder(), D_800D6EE4[text_get_language()]);
    } else {
        sprintf(D_80054B6C, D_8005B4E4, loading_get_sounds_folder(), D_800D6EE4[text_get_language()]);
    }
    D_800D6EC8 = cd_load_file(D_80054B6C);
    snd_install_bank(D_800D6EC8, 1);
}
