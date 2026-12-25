/* menu_open_solo_driver_list - Prepares the driver choice for one player: throws away a half-made new driver if the player came back, then lists the drivers already in memory by name, up to four. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 *text; u32 f0 : 16; u32 f16 : 1; u32 f17 : 1; u32 f18 : 14; s32 unk8; s32 unkC; s32 unk10; } Item;
typedef struct { u8 pad0[7]; s8 unk7; s32 unk8; s32 unkC; Item items[6]; } Menu;
extern s32 D_80098824;
extern u8 D_80098834;
extern u8 D_8009AE90[][0x28];
extern s8 D_8009B588;
s32 save_count_free_profiles(void);

void menu_open_solo_driver_list(Menu *arg0, u8 arg1) {
    s32 i;
    s32 s;

    if (arg1) {
        if (D_80098834 != 0) {
            race_enter_human_player(0, 0);
            save_reset_player_profile(0);
        }
        save_detach_player_profile(0);
    }
    D_80098834 = 0;
    menu_set_profile_screen_player(1);
    race_set_player_count(1);
    D_8009B588 = 1;
    D_80098824 = arg0->unk8;
    save_request_card_check();
    for (i = 0; i < 4; i++) {
        if (i < save_count_free_profiles()) {
            s = text_get_string(0x168);
            sprintf(D_8009AE90[i], s, save_get_free_profile_name(i));
            arg0->items[i + 2].text = D_8009AE90[i];
            arg0->items[i + 2].f16 = 1;
            arg0->items[i + 2].f17 = 1;
        } else {
            arg0->items[i + 2].f16 = 0;
            arg0->items[i + 2].f17 = 0;
        }
    }
    if (save_count_free_profiles() > 0) {
        arg0->unk7 = 2;
    } else {
        arg0->unk7 = 0;
    }
}
