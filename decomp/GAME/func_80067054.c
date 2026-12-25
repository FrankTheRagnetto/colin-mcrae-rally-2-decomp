/* menu_apply_display_options - Puts the choices of the pause menu's display page to work: split-screen direction and speed unit, then rebuilds the race screen layout to match. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x13]; u8 unk13; } Item;
typedef struct { u8 pad0[8]; Item items[8]; } Menu;
extern u8 D_800D6B78;
s32 menu_find_line_index(Menu *, s32);

void menu_apply_display_options(Menu *arg0) {
    gfx_set_split_stacked(arg0->items[menu_find_line_index(arg0, 2)].unk13);
    hud_layout_progress_bar();
    menu_set_speed_in_mph(arg0->items[menu_find_line_index(arg0, 4)].unk13);
    hud_update_speed_and_revs(D_800D6B78);
}
