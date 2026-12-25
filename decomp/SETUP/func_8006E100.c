/* menu_handle_service_undo_button - Handles the triangle button in the service area: closes the enlarged stage picture, or undoes the chosen repair or set-up change and gives the time back. */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x13]; u8 id; } Item;
typedef struct { u8 pad0[7]; s8 cur; Item item[1]; } Menu;
typedef struct { u8 pad0[8]; s32 flags; } Pad;
extern s32 D_80077C64[];
extern s32 D_80077C80[];
s32 menu_get_service_player(void);
u32 pad_get_connected_mask(void);
u8 race_is_taking_turns(void);
Pad *pad_get_state(s32);
s32 menu_find_line_index(Menu *, s32);
void menu_map_start_zoom(s32, s32);
u8 menu_is_part_repaired(s32, s32);
void menu_undo_repair(s32, s32);
u8 menu_is_setup_item_changed(s32, s32);
void menu_undo_setup_item(s32, s32);

void menu_handle_service_undo_button(Menu *arg0) {
    s32 port = 0;
    s32 id;

    if (menu_get_service_player() == 1 && pad_get_connected_mask() >= 2) {
        port = race_is_taking_turns() == 0;
    }
    if (pad_get_state(port)->flags & 0x1000) {
        if (arg0->cur == menu_find_line_index(arg0, 0)) {
            menu_map_start_zoom(0, 1);
        } else if (arg0->cur == menu_find_line_index(arg0, 2)) {
            id = arg0->item[menu_find_line_index(arg0, 2)].id;

            if (menu_is_part_repaired(menu_get_service_player(), D_80077C80[id])) {
                menu_undo_repair(menu_get_service_player(), D_80077C80[id]);
            }
        } else if (arg0->cur == menu_find_line_index(arg0, 1)) {
            id = arg0->item[menu_find_line_index(arg0, 1)].id;

            id = D_80077C64[id];
            if (menu_is_setup_item_changed(menu_get_service_player(), id)) {
                menu_undo_setup_item(menu_get_service_player(), id);
            }
        }
    }
}
