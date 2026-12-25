/* menu_reset_race_display - The «default» line of the pause page for the race screen: turns every on-screen item back on, saves that choice for the player and updates the switches on the page. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x18]; struct { u8 a[3], b, c[16]; } e[1]; } S;
extern u8 D_800D6B78;
extern u8 D_800DA205;

void menu_reset_race_display(void *arg0) {

    D_800DA205 = (D_800DA205 | 0x9C) & 0xFC;
    save_set_player_race_display((D_800D6B78 + race_get_current_turn()) & 0xFF, &D_800DA205);
    M2C_FIELD(arg0, s8 *, 0x1B) = (s8) (((u8) D_800DA205 >> 2) & 1);
    M2C_FIELD(arg0, s8 *, 0x2F) = (s8) (((u8) D_800DA205 >> 3) & 1);
    M2C_FIELD(arg0, s8 *, 0x43) = (s8) (((u8) D_800DA205 >> 4) & 1);
    M2C_FIELD(arg0, s8 *, 0x57) = (s8) ((u8) D_800DA205 >> 7);
    if (gfx_is_split_screen() & 0xFF) {
        if (race_has_codriver() & 0xFF) {
            ((S *)arg0)->e[menu_find_line_index(arg0, 4)].b = 1;
        }
    } else if (race_has_codriver() & 0xFF) {
        ((S *)arg0)->e[menu_find_line_index(arg0, 4)].b = 2;
    }
}
