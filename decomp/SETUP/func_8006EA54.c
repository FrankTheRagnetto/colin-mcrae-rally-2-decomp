/* car_confirm_setup_change - Confirms a new car set-up value: a change costs service time only once, and going back to the original value gives the time back. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad0[0xB]; u8 b; u8 pad[8]; } Ent;
typedef struct { u8 pad0[0x10]; Ent e[1]; } Obj;
extern s32 D_80077C64[];
void menu_request_page(s32);
s32 menu_get_setup_time(s32);
s32 menu_get_service_player(void);
s32 menu_get_service_time_left(s32);
Obj *menu_service_get_main(void);
u8 menu_is_setup_item_changed(s32, s32);
u8 menu_is_original_setup_value(s32, s32, s32);

void car_confirm_setup_change(void *arg0) {
    s32 i;
    s32 id;
    s32 v;
    s32 t;
    s32 n;
    Obj *o;

    i = menu_find_line_index(menu_service_get_main(), 1);
    o = menu_service_get_main();

    n = o->e[i].b;
    id = D_80077C64[n];
    v = M2C_FIELD(arg0, u8 *, 0x1B);
    if (menu_is_setup_item_changed(menu_get_service_player(), id) && menu_is_original_setup_value(menu_get_service_player(), id, v)) {
        menu_undo_setup_item(menu_get_service_player(), id);
        menu_request_page(M2C_FIELD(arg0, s32 *, 8));
    } else if (!menu_is_original_setup_value(menu_get_service_player(), id, v)) {
        t = menu_get_service_time_left(menu_get_service_player());
        if (t - menu_get_setup_time(id) >= 0 || menu_is_setup_item_changed(menu_get_service_player(), id)) {
            menu_change_setup_item(menu_get_service_player(), id, v);
            menu_request_page(M2C_FIELD(arg0, s32 *, 8));
        }
    } else {
        menu_request_page(M2C_FIELD(arg0, s32 *, 8));
    }
}
