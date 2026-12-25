/* gfx_setup_race_scene - Prepares the screen and the 3D view for a race: screen mode, view distance, no automatic background fill, picture pace and button repeat, with room for many more flat pictures in the championship ending scene. */
typedef int s32; typedef signed char s8;
s32 race_is_championship_finale(void);
s32 race_is_arcade(void);
void gfx_create_sprite_list(s32);
void gfx_change_screen_mode(s32);
void gfx_reset_scene_drawing(void);
void gfx_clear_glows(void);
void gfx_set_race_view_distances(s32);
s32 gfx_set_triangle_depth_offset(s32);
void gfx_set_background_dimmed(s32, s32, s32, s32);
void gfx_set_colour_strength(s32);
void gfx_set_frame_interval(s32);
void pad_set_button_repeat(s32, s32, s32);
void gfx_set_draw_list_shortening(s8);

void gfx_setup_race_scene(void) {
    if (race_is_championship_finale() != 0) {
        gfx_create_sprite_list(1000);
    } else {
        gfx_create_sprite_list(100);
    }
    gfx_change_screen_mode(5);
    gfx_reset_scene_drawing();
    gfx_clear_glows();
    gfx_set_race_view_distances(-1);
    gfx_set_triangle_depth_offset(0x20);
    gfx_set_background_dimmed(0, 0, 0, 0);
    gfx_set_colour_strength(0xFF);
    gfx_set_frame_interval(2);
    pad_set_button_repeat(0xF0, 0x10, 8);
    if (race_is_arcade() != 0) {
        gfx_set_draw_list_shortening(0);
    } else {
        gfx_set_draw_list_shortening(1);
    }
}
