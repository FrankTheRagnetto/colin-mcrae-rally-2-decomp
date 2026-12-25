/* race_draw_driving_state - Draws the race while the players are driving, with all the race information on screen. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 r, g, b, a; } Color;
extern Color D_8005AF78;
void gfx_prepare_player_view(s32, u8, s32);
void gfx_draw_player_view(s32, u8);

void race_draw_driving_state(s32 arg0, u8 arg1) {
    Color c = D_8005AF78;

    gfx_prepare_player_view(arg0, arg1, 1);
    gfx_draw_player_view(arg0, arg1);
}
