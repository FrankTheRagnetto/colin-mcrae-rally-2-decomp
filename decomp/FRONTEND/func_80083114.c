/* menu_open_display_options - When the display options page opens, sets its three switches to the current choices: how the split screen is divided, ghost car on or off, and miles or kilometres per hour. */
typedef int s32; typedef unsigned char u8;
typedef struct { u8 pad[0x13]; u8 sel; } Item;
typedef struct { u8 pad[8]; Item items[1]; } Menu;
s32 menu_find_line_index();
u8 gfx_is_split_stacked();
u8 race_is_ghost_enabled();
u8 hud_is_speed_in_mph();

void menu_open_display_options(Menu *arg0, u8 arg1) {
    if (arg1 == 0) {
        if (gfx_is_split_stacked()) {
            arg0->items[menu_find_line_index(arg0, 0)].sel = 1;
        } else {
            arg0->items[menu_find_line_index(arg0, 0)].sel = 0;
        }
        if (race_is_ghost_enabled()) {
            arg0->items[menu_find_line_index(arg0, 2)].sel = 0;
        } else {
            arg0->items[menu_find_line_index(arg0, 2)].sel = 1;
        }
        if (hud_is_speed_in_mph()) {
            arg0->items[menu_find_line_index(arg0, 3)].sel = 1;
        } else {
            arg0->items[menu_find_line_index(arg0, 3)].sel = 0;
        }
    }
}
