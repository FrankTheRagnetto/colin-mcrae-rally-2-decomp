/* menu_enter_button_layout - Moves from the settings page to the button page: stores the switches, makes a working copy of the settings, and locks throttle and brake for the pedal-type controller. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 *text; u32 f0 : 16; u32 f16 : 1; u32 f17 : 15; s32 unk8; s32 unkC; s32 unk10; } Item;
typedef struct { u8 pad0[0x10]; Item items[2]; } Menu;
typedef struct { s32 w[18]; } Conf;
extern s32 D_80090980;
extern Conf D_8009A3DC;
extern Conf D_8009A428;
Menu *menu_get_button_layout_page(void);

void menu_enter_button_layout(s32 arg0) {
    Item *a;
    Item *b;

    menu_save_controller_options(arg0, 0);
    if (pad_get_type(D_80090980) == 4) {
        a = &menu_get_button_layout_page()->items[0];
        b = &menu_get_button_layout_page()->items[1];
        a->f16 = 0;
        b->f16 = 0;
    }
    D_8009A3DC = D_8009A428;
}
