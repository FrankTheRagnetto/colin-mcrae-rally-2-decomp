/* save_open_driver_load_page - Opens the page for loading a saved driver: picks the memory card slot for this player, silences the menu sound, remembers the cursor and starts with nothing selected. */
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x0; u32 lo : 25; u32 hi : 7; u8 p8[0xB]; u8 val; } Item;
typedef struct { u8 p0[7]; s8 sel; Item items[3]; } Menu;
extern s32 D_8009AF6C;
extern s32 D_8009AF70;
extern u8 D_8009B588;
u8 race_get_player_count(void);
void menu_set_sounds_enabled(s32);
u8 menu_get_players_left(void);
void menu_set_active_pad(s32);

void save_open_driver_load_page(Menu *arg0, u8 arg1) {
    menu_set_active_pad(race_get_player_count() - menu_get_players_left());
    menu_set_sounds_enabled(0);
    D_8009AF6C = arg0->sel;
    D_8009AF70 = arg0->items[arg0->sel].val;
    if (arg1 == 0) {
        arg0->sel = 3;
        arg0->items[0].val = 0;
        arg0->items[1].val = 0;
        arg0->items[2].val = 0;
        arg0->items[0].hi = 0;
        D_8009B588--;
    }
}
