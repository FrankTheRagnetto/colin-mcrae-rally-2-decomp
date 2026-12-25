/* gfx_prepare_player_view - Gets one player's view of the race ready: chooses the part of the screen, places the camera, shows the right cars and objects, and adds tyre marks and, if wanted, the race information. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
extern u8 *D_800DA270;
extern s32 D_800DAD94[];
void gfx_stub_before_view_draw(s32, s32, u8 *, s32);
u8 gfx_is_split_stacked(void);
u8 track_is_night(void);
u8 race_get_view_count(void);
u8 race_has_rival_cars(void);
u8 race_is_championship_finale(void);
u8 race_is_paused(void);
u8 menu_is_race_display_open(s32);
s32 gfx_get_scene_root(void);
u8 race_is_shared_results_stage(void);
void cam_apply_lens_and_distance(u8);
void hud_allow_message(void);
s16 car_get_count(void);
s16 *car_get_active_list(void);
void trk_show_objects_for_view(s32);
u8 gfx_is_split_screen(void);
void gfx_draw_car_shadows(s16 *, s16, u8 *, s32);
void hud_draw_speedo(s32, u8 *);
void hud_draw_race_info(s32, u8 *);
void hud_draw_codriver_arrows(s32, u8 *);
void gfx_add_skid_marks(s32);
void gfx_find_skid_mark_centres(s32);
void gfx_draw_all_skid_marks(void);
void gfx_update_view_areas(void);
u8 *gfx_get_view_draw_area(s32);
void gfx_set_car_part_views(s32);
void gfx_darken_car_in_shade(s32);

static inline u8 *pick(s32 k) {
    if (race_get_view_count() == 1) return gfx_get_view_draw_area(0);
    if (race_is_shared_results_stage()) return gfx_get_view_draw_area(0);
    if (gfx_is_split_stacked()) return gfx_get_view_draw_area(k + 1);
    return gfx_get_view_draw_area(k + 3);
}

void gfx_prepare_player_view(s32 arg0, u8 arg1, u8 arg2) {
    s32 k;
    s16 *p;
    s16 n;
    s32 i;
    u32 j;

    if (arg1 != 0 || !race_is_shared_results_stage()) {
        k = arg1;
        p = car_get_active_list();
        n = car_get_count();
        gfx_update_view_areas();
        D_800DA270 = pick(k);
        trk_show_objects_for_view(k);
        if (!track_is_night()) {
            for (i = 0; i < n; i++) {
                gfx_darken_car_in_shade(i);
            }
        }
        if (race_is_shared_results_stage()) {
            for (j = 0; j < 2; j++) {
                gfx_set_car_part_views(j);
            }
        }
        gfx_stub_before_view_draw(gfx_get_scene_root(), D_800DAD94[arg1], D_800DA270, k);
        cam_apply_lens_and_distance(arg1);
        gfx_draw_car_shadows(p, n, D_800DA270 + 0x84, k);
        if (!race_has_rival_cars() && !gfx_is_split_screen()) {
            if (!race_is_paused()) {
                gfx_find_skid_mark_centres(arg1);
                gfx_add_skid_marks(arg1);
            }
            gfx_draw_all_skid_marks();
        }
        hud_allow_message();
        if ((!race_is_paused() || menu_is_race_display_open(arg1)) && !race_is_championship_finale()) {
            if (race_get_view_count() == 1 && arg2 && !((arg1 >> 4) >> 4)) {
                hud_draw_speedo(arg1, D_800DA270 + 0x84);
                hud_draw_race_info(arg1, D_800DA270 + 0x84);
                hud_draw_codriver_arrows(arg1, D_800DA270 + 0x84);
            }
            if (race_get_view_count() == 2 && arg2) {
                hud_draw_speedo(arg1, D_800DA270 + 0x84);
                hud_draw_race_info(arg1, D_800DA270 + 0x84);
                hud_draw_codriver_arrows(arg1, D_800DA270 + 0x84);
            }
        }
    }
}
