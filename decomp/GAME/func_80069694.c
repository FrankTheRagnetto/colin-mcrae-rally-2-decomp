/* race_draw_results_state - Draws the end-of-stage screen: the replay without race information, with the results menu on top. */
typedef unsigned char u8; typedef int s32;
void gfx_prepare_player_view(u8 *, u8, s32);
void menu_draw_race_end_menu(void);
void gfx_draw_player_view(u8 *, u8);

void race_draw_results_state(u8 *arg0, u8 arg1) {
    gfx_prepare_player_view(arg0, arg1, 0);
    if (arg1 == *arg0 - 1) {
        menu_draw_race_end_menu();
    }
    gfx_draw_player_view(arg0, arg1);
}
