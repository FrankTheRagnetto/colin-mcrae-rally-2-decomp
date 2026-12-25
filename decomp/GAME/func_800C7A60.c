/* hud_choose_speedo_style - Chooses for each player the bar or the needle rev counter: always the bar on a split screen, otherwise the player's setting, or the style that belongs to the car. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 flags; u8 pad1[3]; } Entry;
extern u8 D_800D7EAC[];
extern s8 D_800E23F4;
extern u8 D_800E2420[];
u8 race_get_player_count(void);
u8 gfx_is_split_screen(void);
Entry *save_get_player_race_display(u8);
u8 race_get_player_car(u8);
s32 car_get_base_model(u8);

void hud_choose_speedo_style(void) {
    s32 i;

    for (i = 0; i < race_get_player_count(); i++) {
        if (gfx_is_split_screen()) {
            D_800E2420[i] = 1;
            D_800E23F4 = 1;
        } else {
            if ((save_get_player_race_display(i)->flags & 0x60) == 0) {
                D_800E2420[i] = D_800D7EAC[car_get_base_model(race_get_player_car(i))];
            } else if ((save_get_player_race_display(i)->flags & 0x60) == 0x20) {
                D_800E2420[i] = 1;
            } else {
                D_800E2420[i] = 0;
            }
            D_800E23F4 = 0;
        }
    }
}
