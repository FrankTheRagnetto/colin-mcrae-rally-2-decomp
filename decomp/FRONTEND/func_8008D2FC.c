/* menu_get_car_picture_right - Gives the right of the three pictures on the car choice page, the one that differs for every car version, first swapping all three if another car is now selected. */
typedef int s32;
extern s32 D_80098860;
extern s32 D_80098864;
extern s32 D_8015922C[];
extern s32 D_80159260[];
extern s32 D_80159294[];
s32 car_get_base_model(s32);
void gfx_load_picture(s32, s32);

s32 menu_get_car_picture_right(s32 arg0) {
    s32 i;

    if (arg0 != D_80098864) {
        i = car_get_base_model(arg0);
        gfx_load_picture(D_80159260[i], 0x400);
        gfx_load_picture(D_8015922C[i], 0x400);
        gfx_load_picture(D_80159294[arg0], 0x400);
        D_80098864 = arg0;
    }
    return D_80098860;
}
