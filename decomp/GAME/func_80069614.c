/* race_draw_finished_state - Draws the race after a player crosses the line; with two views the race information disappears after a little over three seconds. */
typedef unsigned char u8; typedef int s32;
s32 race_get_view_count(void);
u8 race_get_time_since_finish(void);
void gfx_prepare_player_view();
void gfx_draw_player_view();

void race_draw_finished_state(s32 arg0, u8 arg1) {
    if (race_get_time_since_finish() < 100 || (race_get_view_count() & 0xFF) == 1) {
        gfx_prepare_player_view(arg0, arg1, 1);
    } else {
        gfx_prepare_player_view(arg0, arg1, 0);
    }
    gfx_draw_player_view(arg0, arg1);
}
