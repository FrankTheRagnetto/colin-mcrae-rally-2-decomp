/* menu_apply_race_display - Turns the switches on the race screen pause page into the player's display settings and applies them at once, so the change is seen behind the menu. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[0x13]; u8 v; } It;
typedef struct { u8 h[8]; It it[8]; } M;
typedef struct { u8 a : 2; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 2; u8 b7 : 1; } F;
extern u8 D_800D6B78;
extern F D_800DA205;
void save_set_player_race_display(u8, F *);
s32 menu_find_line_index(M *, s32);
u8 race_get_current_turn(void);
u8 race_has_codriver(void);
u8 gfx_is_split_screen(void);
void hud_choose_speedo_style(void);

void menu_apply_race_display(M *arg0) {
    D_800DA205.b2 = arg0->it[0].v;
    D_800DA205.b3 = arg0->it[1].v;
    D_800DA205.b7 = arg0->it[3].v;
    if (race_has_codriver()) {
        if (gfx_is_split_screen()) {
            if (arg0->it[menu_find_line_index(arg0, 4)].v == 0) {
                D_800DA205.a = 2;
            } else {
                D_800DA205.a = 0;
            }
        } else {
            D_800DA205.a = 2 - arg0->it[menu_find_line_index(arg0, 4)].v;
        }
    }
    if (gfx_is_split_screen()) {
        if (arg0->it[menu_find_line_index(arg0, 2)].v != 0) {
            D_800DA205.b4 = 1;
        } else {
            D_800DA205.b4 = 0;
        }
    } else if (arg0->it[menu_find_line_index(arg0, 2)].v == 0) {
        D_800DA205.b4 = 0;
    } else {
        D_800DA205.b4 = 1;
        D_800DA205.b5 = arg0->it[menu_find_line_index(arg0, 2)].v - 1;
    }
    save_set_player_race_display(D_800D6B78 + race_get_current_turn(), &D_800DA205);
    hud_choose_speedo_style();
}
