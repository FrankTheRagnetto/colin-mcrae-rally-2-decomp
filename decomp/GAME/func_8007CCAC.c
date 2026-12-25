/* cam_apply_lens_and_distance - Before a player's view is drawn, sets its zoom and how far the stage is drawn; with the screen split one view above the other, the zoom is cut to two thirds. */
typedef unsigned char u8; typedef int s32;
extern s32 D_800DACB4[];
extern s32 D_800DAD8C[];
u8 race_get_view_count(void);
u8 race_is_shared_results_stage(void);
u8 race_is_taking_turns(void);
u8 gfx_is_split_stacked(void);
void gfx_set_zoom(s32);
void gfx_set_draw_distance(s32);

void cam_apply_lens_and_distance(u8 arg0) {
    if (race_get_view_count() >= 2 && !race_is_shared_results_stage() && !race_is_taking_turns() && gfx_is_split_stacked()) {
        gfx_set_zoom(D_800DAD8C[arg0] * 2 / 3);
    } else {
        gfx_set_zoom(D_800DAD8C[arg0]);
    }
    gfx_set_draw_distance(D_800DACB4[arg0]);
}
