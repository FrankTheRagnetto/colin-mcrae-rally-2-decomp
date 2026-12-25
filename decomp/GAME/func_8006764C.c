/* gfx_draw_player_view - Draws one player's view and, on the last one, shows the finished picture. Also adds screen fades, the line between split screens and the message for a player who has finished while the other is still driving. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 pad0[0x38]; u8 x38[4]; } Scr;
typedef struct { u8 kind; u8 pad[7]; } Pad;
typedef struct { u8 n; u8 pad1[3]; Pad *pad; } View;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern Col D_8005AF78;
extern u8 D_8005AF7C[];
extern u8 D_8005AF88[];
extern u8 D_8005AF8C[];
extern u8 D_800D6BAC[];
extern u8 D_800D6BB4[];
extern s32 D_800DA270;
extern s32 D_800DAD94[];
u8 race_get_game_mode(void);
u8 gfx_is_split_stacked(void);
u8 *race_get_player_driver_name(u8);
u8 race_get_view_count(void);
u8 race_has_rival_cars(void);
u8 race_is_duel_rule_on(void);
s32 race_get_duel_rule(void);
void gfx_present_frame(void);
void sprintf();
void gfx_draw_scene(s32, s32, s32, s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
u8 race_is_paused(void);
s32 gfx_get_scene_root(void);
u8 race_get_time_since_finish(void);
s8 race_get_collision_loser(void);
u8 race_is_shared_results_stage(void);
void hud_draw_message(u8 *, Col *, s32, s32, s32, s32);
void gfx_draw_screen_fade(u8, Rect *, u8);
u8 menu_is_results_top_page(void);
u8 gfx_is_split_screen(void);
Rect *gfx_get_view_area(s32);
u8 *race_get_knockout_short_name(s32, s32);
s32 race_get_knockout_match(void);

void gfx_draw_player_view(View *arg0, s32 arg1) {
    Rect r;
    Col col = D_8005AF78;
    u8 buf[8];
    s32 i, who;

    if (arg1 != 0 || !race_is_shared_results_stage()) {
        who = arg1;
        if (arg1 == arg0->n - 1) {
            for (i = 0; i < race_get_view_count(); i++) {
                if (race_is_paused()) {
                    gfx_draw_screen_fade(i, gfx_get_view_area(i), 1);
                } else {
                    gfx_draw_screen_fade(i, gfx_get_view_area(i), 0);
                }
                if (arg0->pad[i].kind == 7 && arg0->pad[(i + 1) % 2].kind == 6 && !race_is_paused() && race_get_view_count() >= 2 && race_get_time_since_finish() == 100) {
                    if (race_has_rival_cars()) {
                        if (race_is_duel_rule_on() && race_get_duel_rule() == 0) {
                            gfx_draw_color_box(D_80049A00->x38, gfx_get_view_area(i), D_800D6BB4, 0);
                            sprintf(D_80054B6C, D_8005AF7C, text_get_string(0x85), text_get_string(0x87), race_get_player_driver_name((i + 1) % 2));
                            hud_draw_message(D_80054B6C, &col, i, 0, -1, -1);
                        }
                    } else {
                        gfx_draw_color_box(D_80049A00->x38, gfx_get_view_area(i), D_800D6BB4, 0);
                        if (race_get_collision_loser() != -1 && race_get_collision_loser() == i) {
                            if (race_get_game_mode() == 4) {
                                sprintf(buf, D_8005AF88, race_get_knockout_short_name(race_get_knockout_match(), i));
                            } else {
                                sprintf(buf, D_8005AF88, race_get_player_driver_name(i));
                            }
                            sprintf(D_80054B6C, D_8005AF8C, text_get_string(0x94), buf);
                        } else {
                            if (race_get_game_mode() == 4) {
                                sprintf(buf, D_8005AF88, race_get_knockout_short_name(race_get_knockout_match(), (i + 1) % 2));
                            } else {
                                sprintf(buf, D_8005AF88, race_get_player_driver_name((i + 1) % 2));
                            }
                            sprintf(D_80054B6C, D_8005AF7C, text_get_string(0x86), text_get_string(0x87), buf);
                        }
                        hud_draw_message(D_80054B6C, &col, i, 0, -1, -1);
                    }
                }
                if (!race_is_shared_results_stage() && gfx_is_split_screen() && !race_is_paused() && i == 1 && (arg0->pad[1].kind != 8 || menu_is_results_top_page())) {
                    if (gfx_is_split_stacked()) {
                        r.x = 0;
                        r.w = gfx_get_view_area(1)->w;
                        r.y = gfx_get_view_area(1)->y;
                        r.h = 1;
                    } else {
                        r.x = gfx_get_view_area(1)->x;
                        r.w = 1;
                        r.y = gfx_get_view_area(1)->y;
                        r.h = gfx_get_view_area(1)->h;
                    }
                    gfx_draw_color_box(D_80049A00->x38, &r, D_800D6BAC, 0);
                }
            }
        }
        gfx_draw_scene(gfx_get_scene_root(), D_800DAD94[arg1], D_800DA270, who);
        if ((u8)arg1 == arg0->n - 1) {
            gfx_present_frame();
        }
    }
}
