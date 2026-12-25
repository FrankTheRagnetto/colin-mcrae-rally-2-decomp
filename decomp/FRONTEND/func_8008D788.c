/* menu_init_main_animation - Sets the starting positions of the main menu animation: 200 letters spread evenly along a line, one dot with a tail, six more dots with tails, and the shape for the selected row. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80098878;
extern s32 D_800A3D8C;
extern s32 D_800A3D90;
extern s32 D_800A3D94;
extern s32 D_800A3D9C[];
extern s32 D_800A3DDC[][10];
extern s32 D_800A3ECC[];
extern s32 D_800A3F8C[];
s32 menu_get_clock(void);
s32 menu_get_main_choice_change_time(void);
typedef struct { s16 a; s16 pad[9]; } Ent;
typedef struct { u8 pad[7]; s8 idx; u8 pad8[0x10]; Ent e[1]; } Prof;
Prof *menu_get_main_page(void);

void menu_init_main_animation(void) {
    s32 i, j;
    Prof *p;

    for (i = 0; i < 0xC8; i++) {
        D_800A3F8C[i] = (i << 16) / 200;
    }
    for (i = 0; i < 0xF; i++) {
        D_800A3D9C[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 10; j++) {
            D_800A3DDC[i][j] = (i << 14) / 6;
        }
        D_800A3ECC[i] = 0;
    }
    D_80098878 = -1;
    p = menu_get_main_page();
    switch (p->e[menu_get_main_page()->idx].a) {
    case 0:
        D_800A3D8C = 0;
        D_800A3D90 = 0;
        D_800A3D94 = 0;
        break;
    case 1:
        D_800A3D8C = 1;
        D_800A3D90 = 1;
        D_800A3D94 = 1;
        break;
    case 2:
        D_800A3D8C = 2;
        D_800A3D90 = 2;
        D_800A3D94 = 2;
        break;
    case 4:
        D_800A3D8C = 3;
        D_800A3D90 = 3;
        D_800A3D94 = (u32)(menu_get_clock() - menu_get_main_choice_change_time()) / 50 % 3;
        break;
    case 5:
        D_800A3D8C = 6;
        D_800A3D90 = 6;
        D_800A3D94 = 6;
        break;
    }
}
