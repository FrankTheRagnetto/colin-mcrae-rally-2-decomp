/* menu_get_car_picture_left - Gives the left of the three pictures on the car choice page, first swapping all three if another car is now selected. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_80098858;
extern s32 D_80098864;
extern s32 D_8015922C[];
extern s32 D_80159260[];
extern s32 D_80159294[];
s32 car_get_base_model();
void gfx_load_picture(s32, s32);

s32 menu_get_car_picture_left(s32 arg0) {
    s32 i;

    if (arg0 != D_80098864) {
        i = car_get_base_model();
        gfx_load_picture(D_80159260[i], 0x400);
        gfx_load_picture(D_8015922C[i], 0x400);
        gfx_load_picture(D_80159294[arg0], 0x400);
        D_80098864 = arg0;
    }
    return D_80098858;
}
