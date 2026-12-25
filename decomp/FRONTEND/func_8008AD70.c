/* menu_pick_arcade_race_car - Stores the car a player picked for an arcade single race, picks the rivals' cars to go with it and gives menu control back to the first controller. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern u8 D_8009B530[][4];
extern u8 D_8009B588;
typedef struct { s8 p[8]; } A;
s32 race_get_player_count(void);
void menu_set_active_pad(s32);
void race_set_player_car(u8, u8);
void menu_pick_arcade_race_car(A *arg0) {
    menu_set_active_pad(0);
    race_set_player_car(race_get_player_count() - 1 - D_8009B588, D_8009B530[arg0->p[7]][0]);
    ai_choose_rival_cars();
}
