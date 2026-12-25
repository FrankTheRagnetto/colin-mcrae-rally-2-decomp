/* menu_load_pictures_and_sounds - Puts the menu pictures into video memory (icons, small animated sets, the first car's three pictures) and loads the menu sound effects. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_80090E88;
extern s32 D_80090EE8;
extern s32 D_80090EEC;
extern s32 D_80090EF0;
extern s32 D_80090EF4;
extern s32 D_80098858;
extern s32 D_8009885C;
extern s32 D_80098860;
extern s32 D_80098864;
extern s32 D_8009AAE8[];
extern s32 D_8009AB6C[];
extern s32 D_8009ACF4;
extern s32 D_8009ADF8;
extern s32 D_8009ADFC;
extern s32 D_8009AE70;
extern s32 D_8009AE74[];
extern s32 D_800A491C[];
extern u8 *D_8015922C[];
extern u8 *D_80159260[];
extern u8 *D_80159294[];
extern u8 *D_8015A1A8[];
extern u8 *D_8015A1B4[];
extern u8 *D_8016A3D4[];
extern u8 D_8016A3F4[];
extern u8 D_80176CB8[];
extern u8 D_80178CF8[];
extern u8 *D_801879D8[];
extern u8 D_801879E8[];
extern u8 D_80187AB8[];
extern u8 D_80187B88[];
extern u8 D_80187C48[];
extern u8 D_80187D08[];
extern u8 D_80187DC8[];
extern u8 D_80187E88[];
extern u8 D_80187F48[];
s32 gfx_load_picture(u8 *, s32);
void func_800283B0(s32);
void snd_install_bank(u8 *, s32);

u8 *menu_load_pictures_and_sounds(void) {
    s32 i, k = 0, r;

    func_800283B0(0);
    D_80090EE8 = gfx_load_picture(D_801879D8[0], 0);
    D_80090EEC = gfx_load_picture(D_801879D8[1], 0);
    D_80090EF0 = gfx_load_picture(D_801879D8[2], 0);
    D_80090EF4 = gfx_load_picture(D_801879D8[3], 0);
    D_800A491C[0] = gfx_load_picture(D_80187B88, 0);
    D_800A491C[1] = gfx_load_picture(D_80187C48, 0);
    D_800A491C[2] = gfx_load_picture(D_80187D08, 0);
    D_800A491C[3] = gfx_load_picture(D_80187DC8, 0);
    D_8009AE70 = gfx_load_picture(D_80187E88, 0);
    D_8009ACF4 = gfx_load_picture(D_80187F48, 0);
    D_8009ADFC = gfx_load_picture(D_801879E8, 0);
    D_8009ADF8 = gfx_load_picture(D_80187AB8, 0);
    for (i = 0; i < 3; i++) {
        D_8009AE74[i] = gfx_load_picture(D_8015A1A8[i], 0);
    }
    for (i = 0; i < 8; i++) {
        D_8009AAE8[i] = gfx_load_picture(D_8015A1B4[i], 0);
    }
    for (i = 0; i < 8; i++) {
        D_8009AB6C[i] = gfx_load_picture(D_8016A3D4[i], 0);
    }
    gfx_load_picture(D_80178CF8, 1);
D_80090E88 = r = gfx_load_picture(D_80176CB8, 1);
    D_80098858 = r = gfx_load_picture(D_80159260[0], 1);
    D_8009885C = r = gfx_load_picture(D_8015922C[0], 1);
    D_80098860 = r = gfx_load_picture(D_80159294[0], 1);
    D_80098864 = 0;
    snd_install_bank(D_8016A3F4, 0);
switch (i) { case 1: i = 0; break; case 2: i = 3; break; }

 return D_80176CB8;
}
