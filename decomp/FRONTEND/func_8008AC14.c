/* menu_open_arcade_gearbox - When the arcade gearbox page opens, shows the automatic or manual choice the current player already has, and refills the car list if the player came back to this page. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x1B]; u8 unk1B; } Menu;
typedef struct { u8 pad0[0x70]; void *unk70; } Obj;
extern u8 D_8009B588;
s32 race_get_player_count(void);
u8 race_get_player_gearbox(u8);
Obj *menu_get_car_strip(void);
void menu_set_active_pad(s32);
void menu_fill_arcade_car_list(void *, s32);

void menu_open_arcade_gearbox(Menu *arg0, u8 arg1) {
    s32 n;

    n = race_get_player_count() - 1;
    n -= D_8009B588;
    arg0->unk1B = race_get_player_gearbox(n);
    n = (u8)race_get_player_count() - 1;
    menu_set_active_pad(n - D_8009B588);
    if (arg1) {
        menu_fill_arcade_car_list(menu_get_car_strip()->unk70, 0);
    }
}
