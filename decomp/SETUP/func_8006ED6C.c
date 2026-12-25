/* menu_open_setup_slider - Opens the slider for the chosen car set-up item if there is enough service time or the change is already paid; otherwise a warning flashes. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { s8 unk0[0x13]; u8 flag; } Entry; /* 0x14 */
typedef struct { s8 pad[8]; Entry e[1]; } Obj;
void menu_prepare_setup_slider();
s32 menu_get_service_player(void);
Obj *menu_service_get_main(void);
s32 menu_find_line_index(Obj *, s32);
u8 menu_can_change_setup_item(s32, u8);
s32 menu_service_get_setup_page(void);
void menu_request_page(s32);
void menu_service_start_time_warning(void);

void menu_open_setup_slider(void) {
    s32 a;
    Obj *o;

    menu_prepare_setup_slider();
    a = menu_get_service_player();
    o = menu_service_get_main();
    if (menu_can_change_setup_item(a, o->e[menu_find_line_index(menu_service_get_main(), 1)].flag)) {
        menu_request_page(menu_service_get_setup_page());
        return;
    }
    menu_service_start_time_warning();
}
