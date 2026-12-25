/* menu_pick_arcade_championship_car - Stores the car a player picked for the arcade championship and picks the rivals' cars to go with it; it also asks for a next page, but the page's own link to the gearbox choice wins. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_8009B530[][4];
extern u8 D_8009B588;
s32 race_get_player_count(void);
void race_set_player_car(u8, u8);
void ai_choose_rival_cars(void);
void menu_set_parent_page(void *, void *);
void menu_request_page(void *);
void *menu_get_driver_select_page(void);
void *menu_get_arcade_group_page(void);
void menu_pick_arcade_championship_car(s8 *arg0) {
    u8 n = race_get_player_count() - 1;
    race_set_player_car(n - D_8009B588, D_8009B530[arg0[7]][0]);
    ai_choose_rival_cars();
    if (D_8009B588 == 0) {
        menu_request_page(menu_get_arcade_group_page());
    } else {
        menu_set_parent_page(menu_get_driver_select_page(), arg0);
        menu_request_page(menu_get_driver_select_page());
    }
}
