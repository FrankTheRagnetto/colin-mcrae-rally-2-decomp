/* menu_service_load_pictures_sounds - Sends the pictures of the service area to picture memory, keeps note of where each is, and loads its sound effects when that program starts. */
typedef unsigned char u8; typedef int s32;
extern s32 D_80077BC0;
extern s32 D_80077BC4;
extern s32 D_80077BC8;
extern s32 D_8007BF50[];
extern s32 D_8007C154[];
extern s32 D_8007C180[];
extern s32 D_8007C1B0;
extern s32 D_8007C1B4;
extern s32 D_8007C1B8;
extern s32 D_8007C844[];
extern s32 D_8007C924;
extern u8 D_80088318[];
extern u8 D_80094BDC[];
extern u8 *D_800A695C[];
extern u8 *D_800A76F4[];
extern u8 D_800A770C[];
extern u8 *D_800A9EAC[];
extern u8 D_800A9ED0[];
extern u8 D_800AA010[];
extern u8 D_800AA0E0[];
extern u8 D_800AA1B0[];
extern u8 *D_800B696C[];
void menu_service_cleanup(void);
void func_800283B0(s32);
void sys_register_cleanup(void (*)(void), s32);
s32 gfx_load_picture(u8 *, s32);
void gfx_set_shine_picture(s32, s32);
void snd_install_bank(u8 *, s32);

u8 *menu_service_load_pictures_sounds(void) {
    s32 i;

    func_800283B0(0);
    sys_register_cleanup(menu_service_cleanup, 0);
    for (i = 0; i < 7; i++) {
        D_8007BF50[i] = gfx_load_picture(D_800A695C[i], 0);
    }
    
    D_8007C154[0] = gfx_load_picture(D_800A76F4[2], 0);
    D_8007C154[1] = gfx_load_picture(D_800A76F4[1], 0);
    D_8007C154[2] = gfx_load_picture(D_800A76F4[0], 0);
    D_8007C1B4 = gfx_load_picture(D_800A76F4[3], 0);
    D_8007C1B8 = gfx_load_picture(D_800A76F4[4], 0);
    D_8007C1B0 = gfx_load_picture(D_800A76F4[5], 0);
    gfx_set_shine_picture(gfx_load_picture(D_800A770C, 0), 0);
    D_80077BC0 = gfx_load_picture(D_800AA010, 0);
    D_80077BC4 = gfx_load_picture(D_800AA0E0, 0);
    D_80077BC8 = gfx_load_picture(D_800AA1B0, 0);
    for (i = 0; i < 9; i++) {
        D_8007C844[i] = gfx_load_picture(D_800A9EAC[i], 0);
    }
    D_8007C924 = gfx_load_picture(D_800A9ED0, 0);
    for (i = 0; i < 12; i++) {
        D_8007C180[i] = gfx_load_picture(D_800B696C[i], 0);
    }
    snd_install_bank(D_80088318, 0);
    return D_80094BDC;
}
