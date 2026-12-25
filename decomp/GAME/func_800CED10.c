/* trk_load_stage - Loads a whole stage from the disc, first its textures and then its main file, and sets up everything in it: light, scenery, route, trackside cameras, weather and ghost, moving the loading bar along. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
u8 *trk_get_stage_fog_flag();
extern M2C_UNK D_80054B6C;
extern M2C_UNK D_8005BDB4;
extern M2C_UNK D_8005BDBC;
extern M2C_UNK D_8005BDC4;
extern s32 D_800D8C98;
extern u8 D_800D8C9C;
extern M2C_UNK D_800E2CD0;
extern s32 D_800E2D10;
extern s32 D_800E2D14;
extern M2C_UNK trk_free_stage;

s32 trk_load_stage(void) {
    M2C_UNK var_a1;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 var_s0;
    u16 temp_a2;
    char *data;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;

    if (D_800D8C9C == 0) {
        sys_register_cleanup(&trk_free_stage, 0);
        D_800D8C9C = 1;
    }
    sprintf(&D_80054B6C, &D_8005BDBC, &D_800E2CD0);
    temp_v0 = cd_open_pack(&D_80054B6C);
    D_800D8C98 = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = cd_take_next_pack_item();
        if (temp_v0_2 != NULL) {
            gfx_load_picture(temp_v0_2, 0x400);
            func_80028448(0);
        }
        temp_v0_3 = cd_take_next_pack_item();
        if (temp_v0_3 != NULL) {
            gfx_load_picture(temp_v0_3, 0x400);
            func_80028448(0);
        }
        sys_resize_memory(D_800D8C98, temp_v0_2 - D_800D8C98);
        sys_free_memory(D_800D8C98);
        sprintf(&D_80054B6C, &D_8005BDC4, &D_800E2CD0);
        temp_v0_4 = cd_open_pack(&D_80054B6C);
        D_800D8C98 = temp_v0_4;
        if (temp_v0_4 != 0) {
            menu_draw_loading_bar(0xF, 1);
            if (D_800D8C98 != 0) {
                var_s0 = 0;
                gfx_load_stage_light();
                do {
                    var_s0 += 1;
                    cd_take_next_pack_item();
                } while (var_s0 < 0x46);
                trk_set_start_lights_placement(cd_take_next_pack_item());
                cd_rewind_pack();
                if (((u32) (track_get_start_time_of_day() & 0xFFFF) >= 0x834U) && ((u32) (race_get_view_count() & 0xFF) >= 2U)) {
                    gfx_set_flat_scenery_colour(1, 0xC8);
                } else if (*trk_get_stage_fog_flag(track_get_stage() & 0xFF) != 0) {
                    gfx_set_flat_scenery_colour(1, 0x64);
                }
                temp_v0_5 = cd_take_next_pack_item();
                if (temp_v0_5 != NULL) {
                    gfx_prepare_model_file(temp_v0_5, gfx_get_scene_root(), 4);
                }
                temp_v0_6 = cd_take_next_pack_item();
                if (temp_v0_6 != NULL) {
                    trk_load_ground_map(temp_v0_6);
                    trk_skip_file_block();
                }
                menu_draw_loading_bar(0x19, 1);
                trk_load_walls();
                temp_v0_7 = cd_take_next_pack_item();
                if (temp_v0_7 != NULL) {
                    gfx_prepare_model_file(temp_v0_7, gfx_get_scene_root(), 4);
                    data = (char *)temp_v0_7 + 0x18;
                    temp_a2 = M2C_FIELD(temp_v0_7, u16 *, 8);
                    trk_set_object_shapes(M2C_FIELD(temp_v0_7, u16 *, 0xC), data + (M2C_FIELD(temp_v0_7, u16 *, 0) * 4) + (M2C_FIELD(temp_v0_7, u16 *, 2) * 0xBC) + (M2C_FIELD(temp_v0_7, u16 *, 4) * 0x4C) + (M2C_FIELD(temp_v0_7, u16 *, 6) << 5) + (temp_a2 * 0x18) + (M2C_FIELD(temp_v0_7, u16 *, 0xA) * 0x1C) + M2C_FIELD(temp_v0_7, s32 *, 0x10) + M2C_FIELD(temp_v0_7, s32 *, 0x14), temp_a2);
                }
                temp_v0_8 = cd_take_next_pack_item();
                if (temp_v0_8 != NULL) {
                    gfx_prepare_model_file(temp_v0_8, gfx_get_scene_root(), 4);
                    sprintf(&D_80054B6C, &D_8005BDB4, &D_800E2CD0);
                }
                gfx_set_flat_scenery_colour(0, 0);
                menu_draw_loading_bar(0x28, 1);
                trk_load_start_spots();
                trk_load_route();
                trk_load_pace_notes();
                cam_set_trackside_list(cd_take_next_pack_item());
                race_setup_checkpoints();
                hud_reset_race_info(0);
                hud_layout_progress_bar();
                if ((race_get_game_mode() & 0xFF) != 4) {
                    race_load_record_splits();
                }
                replay_unpack_stage_recordings();
                if (!(sys_is_attract_demo() & 0xFF) && ((race_get_game_mode() & 0xFF) == 3)) {
                    replay_prepare_recordings();
                }
                gfx_plan_stage_weather();
                race_load_rival_time_table();
                race_generate_rival_times(1);
                temp_s0 = ai_load_driving_file();
                menu_draw_loading_bar(0x3C, 1);
                if (temp_s0 != 0) {
                    sys_resize_memory(D_800D8C98, temp_s0 - D_800D8C98);
                }
                gfx_load_sky();
                gfx_prepare_stage_skies(D_800E2D10, D_800E2D14);
                if ((u32) (track_get_start_time_of_day() & 0xFFFF) >= 0x834U) {
                    gfx_set_night_sky();
                }
                trk_build_square_grid();
                trk_build_object_collisions();
                trk_stub_after_scenery_load();
                gfx_reset_screen_fades();
                return 1;
            }
            /* Duplicate return node #36. Try simplifying control flow for better match */
            return 0;
        }
        goto block_35;
    }
block_35:
    return 0;
}
