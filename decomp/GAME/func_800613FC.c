/* menu_open_sound_options - When the sound page of the pause menu opens, reads the current volumes and stereo or mono choice, shows them, and remembers them in case the player cancels. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 *text; s32 flags; s16 id; u8 padA; s8 val; u8 padC[8]; } Item;
typedef struct { u8 pad0[0x10]; Item items[1]; } Menu;
extern s32 D_800DA240;
extern s32 D_800DA244;
extern s32 D_800DA248;
extern s8 D_800DA24C;
s32 menu_find_line_index(Menu *, s32);
u8 race_has_codriver(void);

void menu_open_sound_options(Menu *arg0) {
    D_800DA240 = snd_get_music_volume();
    D_800DA244 = snd_get_effects_volume();
    D_800DA248 = snd_get_codriver_volume();
    D_800DA24C = snd_get_stereo_option();
    arg0->items[menu_find_line_index(arg0, 0)].val = D_800DA240 / 10;
    arg0->items[menu_find_line_index(arg0, 1)].val = D_800DA244 / 10;
    if (race_has_codriver()) {
        arg0->items[menu_find_line_index(arg0, 2)].val = D_800DA248 / 10;
    }
    arg0->items[menu_find_line_index(arg0, 3)].val = D_800DA24C;
}
