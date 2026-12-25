/* menu_draw_service_area - Draws the service area: the row of page titles, then the page that is open (stages, car set-up, repairs, start, save or leave), and turns the car to show the chosen part. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad0[0xB]; u8 b; u8 pad[8]; } Ent;
typedef struct { u8 pad0[0x10]; Ent e[1]; } Obj;
typedef struct { u8 p[8]; } E8;
typedef struct { u8 p[32]; } E32;
Obj *menu_service_get_main(void);
extern E8 D_80075DE0[];
extern s16 D_80077B80;
extern s32 D_80077C20;
extern E32 D_8007BF9C[];

void menu_draw_service_area(s32 arg0) {
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    u32 temp_v0;

    menu_draw_service_header(0);
    temp_v0 = menu_get_service_page();
    switch (temp_v0) {
    case 1:
        menu_draw_service_time_left();
        menu_draw_service_car_info();
        menu_draw_service_list(7, menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 1)].b, 2, D_80077B80, 0xF2, 0);
        menu_draw_setup_slider(menu_service_get_setup_page(), 0);
        menu_draw_service_item_details(0);
        menu_draw_part_pointers(menu_get_service_player());
        if (D_80077C20 != menu_get_setup_line_part(menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 1)].b)) {
            temp_s1 = menu_get_service_player();
            menu_start_car_turn(temp_s1, &D_80075DE0[menu_get_setup_line_part(menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 1)].b)]);
            temp_s1_2 = menu_get_service_player();
            menu_set_part_pointer_targets(temp_s1_2, &D_8007BF9C[menu_get_setup_line_part(menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 1)].b)]);
            D_80077C20 = menu_get_setup_line_part(menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 1)].b);
            return;
        }
    default:
        return;
    case 2:
        menu_draw_service_time_left();
        menu_draw_service_list(0xB, menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 2)].b, 1, D_80077B80, 0xAA, 0);
        menu_draw_service_item_details(1);
        menu_draw_part_pointers(menu_get_service_player());
        if (D_80077C20 != menu_get_repair_line_part(menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 2)].b)) {
            temp_s1_3 = menu_get_service_player();
            menu_start_car_turn(temp_s1_3, &D_80075DE0[menu_get_repair_line_part(menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 2)].b)]);
            temp_s1_4 = menu_get_service_player();
            menu_set_part_pointer_targets(temp_s1_4, &D_8007BF9C[menu_get_repair_line_part(menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 2)].b)]);
            D_80077C20 = menu_get_repair_line_part(menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 2)].b);
            return;
        }
        break;
    case 0:
        menu_draw_service_stage_page(arg0);
        return;
    case 3:
        menu_draw_service_start_message();
        return;
    case 4:
        menu_draw_service_save_message();
        return;
    case 5:
        menu_draw_service_quit_page();
        break;
    }
}
