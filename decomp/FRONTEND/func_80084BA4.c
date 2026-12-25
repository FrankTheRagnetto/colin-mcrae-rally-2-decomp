/* menu_open_gearbox_choice - Opens the automatic or manual gears page after the car choice, showing the player's present setting; when coming back to it, it also prepares the car list again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x1B]; u8 unk1B; } Arg;
typedef struct { u8 pad[0x70]; s32 unk70; } Ret;
extern u8 D_8009B588;
u8 race_get_player_count();
u8 race_get_game_mode();
s32 race_get_player_gearbox(u8);
Ret *menu_get_car_strip();
void menu_set_active_pad(s32);

void menu_open_gearbox_choice(Arg *arg0, u8 arg1) {
    s32 n;


    arg0->unk1B = race_get_player_gearbox((u8)(race_get_player_count() - 1) - D_8009B588);
n = race_get_player_count() - 1;
    menu_set_active_pad(n - D_8009B588);
    if (arg1 && race_get_game_mode() != 4) {
        menu_build_car_list(menu_get_car_strip()->unk70, 0);
    }
}
