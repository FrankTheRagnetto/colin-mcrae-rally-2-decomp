/* menu_load_race_pictures - Takes four small pictures out of the race's loaded file and prepares them for drawing: the highlighted and plain line markers used by the menus, a box mark and a results picture. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6B54;
extern s32 D_800D6B58;
extern s32 D_800DA1F4;
extern s32 D_800DA1F8;

void menu_load_race_pictures(void) {
    D_800DA1F4 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800DA1F8 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800D6B58 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800D6B54 = gfx_load_picture(cd_take_next_pack_item(), 0);
}
