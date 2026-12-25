/* menu_draw_setup_adjust_page - Draws the car set-up page while the player is moving one setting: the list stays still and the slider is live. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s8 unk0[0x13]; u8 flag; } Entry; /* 0x14 */
typedef struct { s8 pad[8]; Entry e[1]; } Obj;
extern s16 D_80077B80;
Obj *menu_service_get_main(void);
s32 menu_find_line_index(Obj *, s32);
s32 menu_get_service_player(void);

void menu_draw_setup_adjust_page(s32 arg0) {
    Obj *o;

    menu_draw_service_header(1);
    menu_draw_service_time_left();
    menu_draw_service_car_info();
    o = menu_service_get_main();
    menu_draw_service_list(7, o->e[menu_find_line_index(menu_service_get_main(), 1)].flag, 2, D_80077B80, 0xF2, 1);
    menu_draw_setup_slider(arg0, 1);
    menu_draw_service_item_details(0);
    menu_draw_part_pointers(menu_get_service_player());
}
