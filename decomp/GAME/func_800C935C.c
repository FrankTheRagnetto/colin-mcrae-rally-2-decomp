/* hud_draw_speedo - Draws the speedometer and rev counter of a player in the style chosen, if that player has them switched on. */
typedef int s32; typedef unsigned char u8;
extern u8 D_800E2420[];
u8 race_get_current_turn(void);
u8 *save_get_player_race_display(u8);
void hud_draw_bar_speedo(s32, s32);
void hud_draw_needle_speedo(s32, s32);

void hud_draw_speedo(s32 arg0, s32 arg1) {
    if (arg0 < 2 && (*save_get_player_race_display(race_get_current_turn() + arg0) & 0x10)) {
        if (D_800E2420[arg0 + race_get_current_turn()]) {
            hud_draw_bar_speedo(arg0, arg1);
        } else {
            hud_draw_needle_speedo(arg0, arg1);
        }
    }
}
