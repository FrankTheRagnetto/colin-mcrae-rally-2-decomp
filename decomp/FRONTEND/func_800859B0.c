/* menu_store_display_options - Stores the choices of the display options page: how the split screen is divided, ghost car on or off, and miles or kilometres per hour. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x13]; u8 value; } Item;
typedef struct { u8 pad0[8]; Item items[1]; } Menu;
s32 menu_find_line_index(Menu *, s32);
void gfx_set_split_stacked(u8);
void race_set_ghost_enabled(u8);
void menu_set_speed_in_mph(u8);

void menu_store_display_options(Menu *menu) {
    gfx_set_split_stacked(menu->items[menu_find_line_index(menu, 0)].value);
    race_set_ghost_enabled(1 - menu->items[menu_find_line_index(menu, 2)].value);
    menu_set_speed_in_mph(menu->items[menu_find_line_index(menu, 3)].value);
}
