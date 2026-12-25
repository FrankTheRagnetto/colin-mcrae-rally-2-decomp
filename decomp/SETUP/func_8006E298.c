/* menu_update_service_area - Runs the service area on every turn: changes page with a short fade, shows the right player's car, skips parts the car does not have, and finishes delayed actions. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 p[8]; struct { u8 q[0x13]; u8 v; } e[1]; } M0;
typedef struct { u8 p[7]; s8 sel; } M;
typedef struct { u8 q[0x14]; } It;
typedef struct { u8 p0[7]; s8 sel; It it[1]; } Menu;
extern s32 D_80077C24;
extern s32 D_80077C28;
extern s32 D_80077C2C;
extern s32 D_80077C30;
extern s32 D_80077C34;
extern s32 D_80077C38;
extern s32 D_80077C3C;
extern s32 D_80077C48[];
extern s32 D_80077C80[];
extern u32 D_8007C1DC[];
extern s32 D_8007C1F4;
extern s32 D_8007C1F8;
s32 car_get_base_model(u8);
u8 race_get_player_count(void);
u8 race_get_player_car(u8);
void menu_set_allowed_controls(Menu *, u8, u8, u8, u8);
s32 menu_find_line_index(Menu *, s32);
s32 sys_get_clock_hundredths(void);
void car_show_or_hide_in_setup(s32, u8);
s32 menu_get_service_player(void);
u8 car_has_adjustable_part(s32, s32);
void menu_prepare_setup_slider(void);
void menu_handle_service_undo_button(Menu *);
void menu_service_update_time_warning(void);
void menu_service_stop_time_warning(void);
void menu_service_finish_player_turn(void);
void menu_service_quit_rally(void);
void save_store_rally_from_service(void);
Menu *menu_service_get_main(void);
void menu_reset_effect(s32);
#define VAL(k) (menu_service_get_main()->it[menu_find_line_index(menu_service_get_main(), k)].q[0x13])

void menu_update_service_area(Menu *m) {
    s32 i;
    s32 v;
    u8 on;

    if (D_80077C34 > 0) {
        if (--D_80077C34 == 0) {
            menu_service_finish_player_turn();
        }
    }
    if (D_80077C38 > 0) {
        if (--D_80077C38 == 0) {
            menu_service_quit_rally();
        }
    }
    if (D_80077C3C > 0) {
        if (--D_80077C3C == 0) {
            save_store_rally_from_service();
        }
    }
    D_8007C1F4 = sys_get_clock_hundredths();
    if (m->sel != D_80077C24) {
        menu_reset_effect(0);
        menu_reset_effect(1);
        menu_reset_effect(3);
        menu_reset_effect(2);
        menu_reset_effect(5);
        menu_reset_effect(6);
        menu_reset_effect(7);
        if (!(m->sel == 2 && D_80077C24 == 1) && !(m->sel == 1 && D_80077C24 == 2)) {
            menu_reset_effect(4);
        }
        D_8007C1F8 = D_8007C1F4;
        D_8007C1DC[D_80077C24] = 2;
        D_80077C24 = m->sel;
        menu_service_stop_time_warning();
    }
    on = 1;
    for (i = 0; i < 6; i++) {
        switch (D_8007C1DC[i]) {
        case 0:
            if (i == m->sel) {
                menu_set_allowed_controls(m, 0, 0, 0, 0);
            }
            if ((u32)(D_8007C1F4 - D_8007C1F8) >= 2) {
                D_8007C1DC[i] = 1;
            }
            break;
        case 1:
            if (i == m->sel) {
                menu_set_allowed_controls(m, 1, 1, on, 1);
            }
            break;
        case 2:
            if (i == m->sel) {
                menu_set_allowed_controls(m, 0, 0, 0, 0);
            }
            if ((u32)(D_8007C1F4 - D_8007C1F8) >= 2) {
                D_8007C1F8 = D_8007C1F4;
                D_8007C1DC[i] = 3;
                D_8007C1DC[m->sel] = 0;
            }
            break;
        case 3:
            if (i == m->sel) {
                menu_set_allowed_controls(m, 0, 0, 0, 0);
            }
            break;
        }
    }
    if (m->sel == menu_find_line_index(m, 2) || m->sel == menu_find_line_index(m, 1)) {
        for (i = 0; i < race_get_player_count(); i++) {
            if (i == menu_get_service_player()) {
                car_show_or_hide_in_setup(i, 1);
            } else {
                car_show_or_hide_in_setup(i, 0);
            }
        }
    } else {
        for (i = 0; i < race_get_player_count(); i++) {
            car_show_or_hide_in_setup(i, 0);
        }
    }
    if (m->sel != menu_find_line_index(m, 5)) {
        VAL(5) = 1;
    }
    menu_handle_service_undo_button(m);
    v = VAL(1);
    while (1) {
        s32 t = D_80077C48[v];

        if (car_has_adjustable_part(t, car_get_base_model(race_get_player_car(menu_get_service_player())))) {
            break;
        }
        if (v > D_80077C28) {
            v++;
        } else {
            v--;
        }
    }
    VAL(1) = v;
    if (D_80077C28 != v) {
        menu_service_stop_time_warning();
        menu_reset_effect(5);
        menu_reset_effect(7);
    }
    D_80077C28 = v;
    v = VAL(2);
    while (1) {
        s32 t = D_80077C80[v];

        if (car_has_adjustable_part(t, car_get_base_model(race_get_player_car(menu_get_service_player())))) {
            break;
        }
        if (v > D_80077C2C) {
            v++;
        } else {
            v--;
        }
    }
    VAL(2) = v;
    if (D_80077C2C != v) {
        menu_service_stop_time_warning();
        menu_reset_effect(5);
        menu_reset_effect(7);
    }
    D_80077C2C = v;
    v = VAL(0);
    if (D_80077C30 != v) {
        menu_reset_effect(7);
    }
    D_80077C30 = v;
    menu_service_update_time_warning();
    menu_prepare_setup_slider();
}
