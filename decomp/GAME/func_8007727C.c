/* trk_load_walls - While a stage loads, takes the list of invisible walls and trigger lines around the road from the stage file and counts them. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049EA0;
extern s32 D_80049EA4;
extern s8 D_800DA5EC;

u32 cd_get_pack_item_size();
void trk_load_walls(void) {
    D_800DA5EC = 0;
    D_80049EA4 = cd_take_next_pack_item();
    D_80049EA0 = cd_get_pack_item_size() / 28;
}
