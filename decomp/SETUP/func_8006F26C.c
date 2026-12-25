/* menu_service_build_main - Builds the main menu of the service area (stage map, car set-up, repairs, go on, save in championship, quit) and starts its music. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_service_choose_save;
extern M2C_UNK menu_open_setup_slider;
extern M2C_UNK menu_draw_service_area;
extern M2C_UNK D_8005B5D0;
extern M2C_UNK D_8006E298;
extern M2C_UNK D_8006EE00;
extern M2C_UNK D_8006EE74;
extern M2C_UNK D_8006EE98;
extern M2C_UNK D_8006EEC0;
extern M2C_UNK D_8006EF1C;
extern M2C_UNK D_8007C200;

void menu_service_build_main(void) {
    menu_init_page(&D_8007C200, 0, -1, 0, &D_8007C200, 0, 1, 0, 0);
    menu_add_value_line(&D_8007C200, 0, 0x48, race_count_stages_until_service(), 0, 0, 0, &D_8006EE74, 0);
    menu_add_value_line(&D_8007C200, 0, 0x47, 7, 0, 1, 0, &menu_open_setup_slider, 1);
    menu_add_value_line(&D_8007C200, 0, 0x46, 0xB, 0, 1, 0, &D_8006EE00, 2);
    menu_add_value_line(&D_8007C200, 0, 0x3C, 1, 0, 0, 0, &D_8006EE98, 3);
    if (!(race_get_game_mode() & 0xFF)) {
        menu_add_action_line(&D_8007C200, 0, 0xCF, &menu_service_choose_save, -1);
    }
    menu_add_value_line(&D_8007C200, 0, 0x84, 2, 1, 1, 0, &D_8006EEC0, 5);
    menu_set_page_hooks(&D_8007C200, 0, &D_8006E298, &menu_draw_service_area, &D_8006EF1C);
    menu_finish_page(&D_8007C200, 0);
    menu_reset_service_area();
    menu_stub_service_setup();
    car_load_service_models();
    snd_play_music(&D_8005B5D0, (snd_get_music_volume() << 0x10) / 100, 0x20, 0xA, 1);
    menu_set_allowed_controls(&D_8007C200, 0, 0, 0, 0);
}
