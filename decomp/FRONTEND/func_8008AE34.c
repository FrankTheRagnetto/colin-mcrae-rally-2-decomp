/* menu_pick_championship_gearbox - Stores automatic or manual gears for the arcade championship, then goes on to the choice of series, or back to the driver page if another player still has to choose. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x1B]; u8 unk1B; } Obj;
extern u8 D_8009B588;
s32 race_get_player_count(void);
void menu_request_page(s32);
s32 menu_get_driver_select_page(void);
s32 menu_get_arcade_group_page(void);
void save_set_player_auto_gears(u8, u8);

void menu_pick_championship_gearbox(Obj *arg0) {
    s32 n;

    n = race_get_player_count() - 1;
    save_set_player_auto_gears(n - D_8009B588, arg0->unk1B);
    if (D_8009B588 == 0) {
        menu_request_page(menu_get_arcade_group_page());
    } else {
        menu_request_page(menu_get_driver_select_page());
    }
}
