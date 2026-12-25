/* menu_open_race_display - Opens the pause page for the race screen: reads which on-screen items the player has switched on, keeps a copy in case of cancel, and sets the switches on the page. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[7]; u8 v; u8 q[12]; } I;
typedef struct { u8 h[0x14]; I it[8]; } O;
extern u8 D_800D6B78;
extern u8 D_800DA204;
extern u8 D_800DA205;
u8 *save_get_player_race_display(u8);
s32 menu_find_line_index(O *, s32);
u8 gfx_is_split_screen(void);
u8 race_has_codriver(void);

void menu_open_race_display(O *arg0) {
    D_800DA204 = *save_get_player_race_display(D_800D6B78 + race_get_current_turn());
    D_800DA205 = *save_get_player_race_display(D_800D6B78 + race_get_current_turn());
    arg0->it[0].v = (D_800DA205 >> 2) & 1;
    arg0->it[1].v = (D_800DA205 >> 3) & 1;
    if (!(D_800DA205 & 0x10)) {
        arg0->it[2].v = 0;
    } else {
        if (gfx_is_split_screen()) arg0->it[2].v = 1; else arg0->it[2].v = ((D_800DA205 >> 5) & 3) + 1;
    }
    arg0->it[3].v = D_800DA205 >> 7;
    if (race_has_codriver()) {
        if (gfx_is_split_screen()) {
            if ((D_800DA205 & 3) == 2) {
                arg0->it[menu_find_line_index(arg0, 4)].v = 0;
            } else {
                arg0->it[menu_find_line_index(arg0, 4)].v = 1;
            }
        } else {
            arg0->it[menu_find_line_index(arg0, 4)].v = 2 - (D_800DA205 & 3);
        }
    }
}
