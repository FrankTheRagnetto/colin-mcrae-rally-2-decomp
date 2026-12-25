/* menu_show_car_textures - Puts in video memory the pictures of the car being shown, and its other set of four pictures when the tyre choice asks for it. (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_80075D34;
extern s32 D_80075D38;
extern s32 D_800790C0[];
extern s32 D_800790F0[][4];

void menu_show_car_textures(s32 arg0, u8 arg1) {
    s32 i;
    u8 flag = 0;

    if (arg0 != D_80075D34 || (!arg1 && D_80075D38 != 0) || (arg1 && D_80075D38 == 0)) {
        gfx_enable_background_fill(0);
        flag = 1;
        gfx_redisplay_last_frame();
    }
    if (arg0 != D_80075D34 || (!arg1 && D_80075D38 != 0)) {
        D_80075D34 = arg0;
        D_80075D38 = 0;
        if (D_800790C0[arg0] != 0) {
            gfx_load_picture(D_800790C0[arg0], 0x400);
            func_80028448(0);
            car_blank_service_lamp_colors(arg0);
        }
    }
    if (arg1 && D_80075D38 == 0) {
        for (i = 0; i < 4; i++) {
            if (D_800790F0[D_80075D34][i] != 0) {
                gfx_load_picture(D_800790F0[D_80075D34][i], 0x400);
                func_80028448(0);
            }
        }
        D_80075D38 = 1;
    }
    if (flag) {
        gfx_enable_background_fill(1);
        gfx_redisplay_last_frame();
    }
}
