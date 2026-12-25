/* menu_close_main_menu - When the main menu is left, remembers the chosen line and notes whether the player went to the drivers page to manage profiles rather than to start a race. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern s32 D_80098828;
void menu_set_profile_editing(s8);
typedef struct { s16 x; s16 y[9]; } E;
typedef struct { s8 p[8]; s32 a[4]; E e[4]; } A;
void menu_close_main_menu(A *arg0) {
    D_80098828 = arg0->p[7];
    if (arg0->e[arg0->p[7]].x == 0) { menu_set_profile_editing(1); race_set_game_mode(2); }
    else menu_set_profile_editing(0);
}
