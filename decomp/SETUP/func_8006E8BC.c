/* car_repair_selected_part - Repairs the chosen part if the player has enough service time left; if there is damage but not enough time, a warning flashes. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad[0x13]; u8 unk13; } Item;
typedef struct { u8 pad[8]; Item items[1]; } Menu;
typedef struct { s32 unk0; s32 unk4; s32 unk8; } Arg;
extern s32 D_80077C80[];
void menu_request_page(s32);
s32 menu_get_repair_time(s32);
s32 menu_get_service_player(void);
s32 menu_get_service_time_left(s32);
void menu_service_start_time_warning(void);
Menu *menu_service_get_main(void);
s32 menu_find_line_index();
s32 menu_is_part_repaired();
void menu_repair_part();
s32 car_get_repair_damage_percent();

void car_repair_selected_part(Arg *arg0) {
    s32 n;

    n = menu_find_line_index(menu_service_get_main(), 2);
    if (menu_get_service_time_left(menu_get_service_player()) - menu_get_repair_time(*(menu_service_get_main()->items[n].unk13 + D_80077C80)) >= 0
        || (menu_is_part_repaired(menu_get_service_player(), *(menu_service_get_main()->items[n].unk13 + D_80077C80)) & 0xFF)) {
        if (!(menu_is_part_repaired(menu_get_service_player(), *(menu_service_get_main()->items[n].unk13 + D_80077C80)) & 0xFF)) {
            menu_repair_part(menu_get_service_player(), *(menu_service_get_main()->items[n].unk13 + D_80077C80));
        }
        menu_request_page(arg0->unk8);
    } else if (car_get_repair_damage_percent(menu_get_service_player(), *(menu_service_get_main()->items[n].unk13 + D_80077C80), 0) > 0) {
        menu_service_start_time_warning();
    }
}
