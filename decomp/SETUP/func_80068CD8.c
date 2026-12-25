/* menu_draw_service_list - Draws a list of the service area: stages, parts to repair, set-up items or two final choices, with the chosen row lit and unavailable rows dimmed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 x38[4]; } Scr;
typedef struct { u8 pad0[0x1C]; Rect r; } Spr;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B524[];
extern u8 D_8005B530[];
extern u8 D_8005B53C[];
extern u8 D_8005B544[];
extern u8 D_8005B54C[];
extern Col D_80075D94;
extern Col D_80075D98;
extern Col D_80075D9C;
extern Col D_80075DA0;
extern Col D_80075DA4;
extern Col D_80075DAC;
extern Col D_80075DB0;
extern Col D_80075DB4;
extern Col D_80075DB8;
extern Col D_80075DC8;
extern Spr *D_80077BC0;
extern Spr *D_80077BC4;
extern Rect D_8007C11C;
extern Spr *D_8007C154[3];
extern Spr *D_8007C1B0;
extern Spr *D_8007C1B4;
extern Spr *D_8007C1B8;
void sys_fill_memory(void *, s32, s32);
s32 car_get_base_model(u8);
u8 race_get_game_mode(void);
u8 race_get_difficulty(void);
s32 race_get_player_car(u8);
u8 track_get_rally(void);
u8 track_get_stage(void);
u8 race_get_rally_stage_count(u8, u8);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, Col *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, Col *, s32, s32);
s32 car_get_repair_damage_percent(s32, s32, s32);
u8 menu_is_part_repaired(s32, s32);
u8 menu_can_repair_part(s32, s32);
u8 menu_is_setup_item_unchanged(s32, s32);
u8 menu_can_change_setup_item(s32, s32);
s32 menu_get_service_player(void);
u8 car_has_adjustable_part(s32, s32);
s32 menu_get_setup_line_setting(s32);
s32 menu_get_setup_line_part(s32);
s32 menu_get_repair_line_part(s32);
u8 menu_service_is_warning_lit(void);
s32 menu_get_effect_state(s32);
Col *menu_get_highlight_color(void);
void menu_grow_box_one_way(s32, Rect *, s32, s32);
void menu_grow_box_both_ways(s32, Rect *);
void text_draw_typed(s32, s32, s32, u8 *, s16, s16, Col *, Col *, s32);
void text_draw_highlight_sweep(s32, s32, s32, u8 *, s16, s16, Col *, Col *, s32);

#define DRAW(s) \
    if (i != arg1) { \
        gfx_draw_picture_part(s, &(s)->r, &r[2], &D_80075DA0, 0, 0); \
    } else if (menu_service_is_warning_lit()) { \
        gfx_draw_picture_part(s, &(s)->r, &r[2], &D_80075D94, 0, 0); \
    } else { \
        gfx_draw_picture_part(s, &(s)->r, &r[2], &col, 0, 0); \
    }
#define X (x + D_80049A00->w * 20 / 640)
#define Y (D_8007C11C.y + D_80049A00->h * 18 / 480)

void menu_draw_service_list(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, u8 arg5) {
    Col col;
    Rect r[4];
    s16 x;
    s32 y, px, i;
    u8 flag;

    sys_fill_memory(&r[1], 0, sizeof(Rect));
    r[1].x = arg3 * D_80049A00->w / 640;
    r[0] = r[1];
    sys_fill_memory(&r[2], 0, sizeof(Rect));
    r[2].x = D_80049A00->w * 570 / 640;
    r[1] = r[2];
    sys_fill_memory(&r[3], 0, sizeof(Rect));
    r[3].x = D_80049A00->w * 596 / 640;
    r[2] = r[3];
    x = arg3;
    if (arg5) {
        col = D_80075D98;
    } else {
        col = *menu_get_highlight_color();
    }
    px = x * D_80049A00->w / 640;
    y = arg4;
    if (D_80077BC0 != 0) {
        r[0].w = D_80077BC0->r.w;
        r[0].h = D_80077BC0->r.h;
        menu_grow_box_both_ways(1, &r[0]);
    }
    if (D_8007C154[0] != 0) {
        r[1].w = D_8007C154[0]->r.w;
        r[1].h = D_8007C154[0]->r.h;
        menu_grow_box_both_ways(1, &r[1]);
    }
    if (D_8007C1B4 != 0) {
        r[2].w = D_8007C1B4->r.w;
        r[2].h = D_8007C1B4->r.h;
        menu_grow_box_both_ways(1, &r[2]);
    }
    D_8007C11C.x = px;
    D_8007C11C.y = y * D_80049A00->h / 480;
    D_8007C11C.w = D_80049A00->w * 162 / 640;
    D_8007C11C.h = 2;
    menu_grow_box_one_way(0, &D_8007C11C, 1, 1);
    if (arg1 == 0) {
        if (menu_service_is_warning_lit()) {
            gfx_draw_color_box(D_80049A00->x38, &D_8007C11C, &D_80075D94, 0);
        } else {
            gfx_draw_color_box(D_80049A00->x38, &D_8007C11C, &col, 0);
        }
    } else {
        gfx_draw_color_box(D_80049A00->x38, &D_8007C11C, &D_80075DA4, 0);
    }
    for (i = 0; i < arg0; i++) {
        if (D_80077BC0 != 0) {
            r[0].y = D_8007C11C.y + D_80049A00->h * 14 / 480 - D_80077BC0->r.h / 2;
        }
        flag = 0;
        switch (arg2) {
        case 1:
            sprintf(D_80054B6C, D_8005B524, text_get_string(menu_get_repair_line_part(i)));
            flag = !car_has_adjustable_part(menu_get_repair_line_part(i), car_get_base_model(race_get_player_car(menu_get_service_player())));
            r[2].y = D_8007C11C.y + D_80049A00->h * 20 / 480 - D_8007C1B4->r.h / 2;
            if (car_get_repair_damage_percent(menu_get_service_player(), menu_get_repair_line_part(i), 0) > 0 || menu_is_part_repaired(menu_get_service_player(), menu_get_repair_line_part(i))) {
                DRAW(D_8007C1B8);
                if (menu_is_part_repaired(menu_get_service_player(), menu_get_repair_line_part(i))) {
                    DRAW(D_8007C1B4);
                } else if (!menu_can_repair_part(menu_get_service_player(), menu_get_repair_line_part(i))) {
                    DRAW(D_8007C1B0);
                }
            }
            if (car_get_repair_damage_percent(menu_get_service_player(), menu_get_repair_line_part(i), 0) >= 0x43) {
                r[1].y = D_8007C11C.y + D_80049A00->h * 20 / 480 - D_8007C154[0]->r.h / 2;
                gfx_draw_picture_part(D_8007C154[0], &D_8007C154[0]->r, &r[1], &D_80075DC8, 0, 0);
            } else if (car_get_repair_damage_percent(menu_get_service_player(), menu_get_repair_line_part(i), 0) >= 0x22) {
                r[1].y = D_8007C11C.y + D_80049A00->h * 20 / 480 - D_8007C154[0]->r.h / 2;
                gfx_draw_picture_part(D_8007C154[1], &D_8007C154[0]->r, &r[1], &D_80075DC8, 0, 0);
            } else if (car_get_repair_damage_percent(menu_get_service_player(), menu_get_repair_line_part(i), 0) > 0) {
                r[1].y = D_8007C11C.y + D_80049A00->h * 20 / 480 - D_8007C154[0]->r.h / 2;
                gfx_draw_picture_part(D_8007C154[2], &D_8007C154[0]->r, &r[1], &D_80075DC8, 0, 0);
            }
            break;
        case 0:
            if ((race_get_game_mode() == 0 || race_get_game_mode() == 1) && track_get_stage() + i == 10) {
                sprintf(D_80054B6C, D_8005B530, text_get_string(0x97), race_get_rally_stage_count(track_get_rally(), race_get_difficulty()), text_get_string(0x139));
            } else if (track_get_stage() + i == 10) {
                sprintf(D_80054B6C, D_8005B53C, text_get_string(0x97), text_get_string(0x139));
            } else {
                u8 *name = text_get_string(0x97);
                s32 base = track_get_stage();
                s32 n = i + 1;

                sprintf(D_80054B6C, D_8005B544, name, base + n);
            }
            break;
        case 3:
            sprintf(D_80054B6C, D_8005B524, text_get_string(i + 0xFC));
            break;
        case 2:
            sprintf(D_80054B6C, D_8005B524, text_get_string(i + 0xA2));
            flag = !car_has_adjustable_part(menu_get_setup_line_part(i), car_get_base_model(race_get_player_car(menu_get_service_player())));
            r[2].y = D_8007C11C.y + D_80049A00->h * 20 / 480 - D_8007C1B4->r.h / 2;
            if (!flag) {
                DRAW(D_8007C1B8);
                if (!menu_is_setup_item_unchanged(menu_get_service_player(), i)) {
                    DRAW(D_8007C1B4);
                } else if (!menu_can_change_setup_item(menu_get_service_player(), menu_get_setup_line_setting(i))) {
                    DRAW(D_8007C1B0);
                }
            }
            break;
        default:
            sprintf(D_80054B6C, D_8005B54C);
            break;
        }
        if (i == arg1) {
            if (menu_service_is_warning_lit()) {
                if (menu_get_effect_state(3) != 2) {
                    text_draw_typed(3, 0, 0, D_80054B6C, X, Y, &D_80075D94, &D_80075D94, 0x11);
                } else {
                    text_draw_highlight_sweep(7, 0, 4, D_80054B6C, X, Y, &D_80075D94, &D_80075D9C, 0x11);
                }
                if (D_80077BC0 != 0) {
                    gfx_draw_picture_part(D_80077BC0, &D_80077BC0->r, &r[0], &D_80075D94, 0, 0);
                }
            } else {
                if (menu_get_effect_state(3) != 2) {
                    text_draw_typed(3, 0, 0, D_80054B6C, X, Y, &col, &D_80075DB0, 0x11);
                } else {
                    text_draw_highlight_sweep(7, 0, 4, D_80054B6C, X, Y, &col, &D_80075D9C, 0x11);
                }
                if (D_80077BC0 != 0) {
                    gfx_draw_picture_part(D_80077BC0, &D_80077BC0->r, &r[0], &col, 0, 0);
                }
            }
        } else if (flag) {
            text_draw_typed(3, 0, 0, D_80054B6C, X, Y, &D_80075DB8, &D_80075DB4, 0x11);
            if (D_80077BC0 != 0) {
                gfx_draw_picture_part(D_80077BC0, &D_80077BC0->r, &r[0], &D_80075DB8, 0, 0);
            }
        } else {
            text_draw_typed(3, 4, 0, D_80054B6C, X, Y, &D_80075D9C, &D_80075DAC, 0x11);
            if (D_80077BC4 != 0) {
                gfx_draw_picture_part(D_80077BC4, &D_80077BC4->r, &r[0], &D_80075D9C, 0, 0);
            }
        }
        D_8007C11C.y = y * D_80049A00->h / 480 + (i + 1) * (D_80049A00->h * 24 / 480);
        if (i == arg1 || i + 1 == arg1) {
            if (menu_service_is_warning_lit()) {
                gfx_draw_color_box(D_80049A00->x38, &D_8007C11C, &D_80075D94, 0);
            } else {
                gfx_draw_color_box(D_80049A00->x38, &D_8007C11C, &col, 0);
            }
        } else {
            gfx_draw_color_box(D_80049A00->x38, &D_8007C11C, &D_80075DA4, 0);
        }
    }
}
