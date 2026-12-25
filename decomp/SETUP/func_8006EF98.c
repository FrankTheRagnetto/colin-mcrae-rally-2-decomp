/* menu_service_undo_repair - Cancels a repair already chosen in the service area: the part is damaged again and the player gets its repair time back. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x13]; u8 unk13; } Item;
typedef struct { u8 pad0[8]; Item items[8]; } Menu;
typedef struct { u8 pad0[8]; s32 unk8; } Arg;
extern s32 D_80077C80[];
Menu *menu_service_get_main(void);
s32 menu_find_line_index(Menu *, s32);
s32 menu_get_service_player(void);
u8 menu_is_part_repaired(s32, s32);
void menu_undo_repair(s32, s32);
void menu_request_page(s32);

void menu_service_undo_repair(Arg *arg0) {
    s32 n = menu_find_line_index(menu_service_get_main(), 2);
    s32 a = menu_get_service_player();
    u8 k = menu_service_get_main()->items[n].unk13;

    if (menu_is_part_repaired(a, D_80077C80[k])) {
        s32 b = menu_get_service_player();
        u8 l = menu_service_get_main()->items[n].unk13;

        menu_undo_repair(b, D_80077C80[l]);
    }
    menu_request_page(arg0->unk8);
}
