/* gfx_load_weather_pictures - Loads the seven small pictures of the weather, among them the sun's glow, the raindrop and three snowflakes, into video memory. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern s32 D_800D8DA0;
extern s32 D_800E3F9C;
extern s32 D_800E4200;
extern s32 D_800E4218[3];
extern s32 D_800E4254;

void gfx_load_weather_pictures(void) {
    s32 i;

    D_800D8DA0 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800E4254 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800E4200 = gfx_load_picture(cd_take_next_pack_item(), 0);
    D_800E3F9C = gfx_load_picture(cd_take_next_pack_item(), 0);
    for (i = 0; i < 3; i++) D_800E4218[i] = gfx_load_picture(cd_take_next_pack_item(), 0);
}
