/* gfx_draw_screen_fade - Darkens one player's part of the screen by the current amount of fade, by laying a shaded tile over it. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
extern u8 *D_80049A00;
extern s32 D_800DB6E8[];
extern s32 D_800DB708[];
extern u8 D_800DB7C0[];
u8 race_is_shared_results_stage(void);
u8 cam_get_watched_car(u8);
u8 race_get_view_count(void);
void gfx_draw_color_box(u8 *, s32, u8 *, s32);

void gfx_draw_screen_fade(u8 arg0, s32 arg1, u8 arg2) {
    u8 col[4];
    s32 v;
    s32 id;
    s32 c;

    if (race_is_shared_results_stage() && !arg0) {
        return;
    }
    if (D_800DB7C0[arg0] && arg2) {
        return;
    }
    id = cam_get_watched_car(arg0);
    if (arg0 < race_get_view_count()) {
        v = D_800DB708[id];
        if (v > 0) {
        c = (v * 0xFF) >> 16;
        col[0] = c;
        col[1] = c;
        col[2] = c;
        col[3] = 2;
        gfx_draw_color_box(D_80049A00 + 0x38, arg1, col, D_800DB6E8[id]);
        }
    }
}
