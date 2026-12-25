/* loading_index_main_folder - Notes once where the files of the game's main folder sit on the disc, so they can be opened quickly later. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80048174;
extern u8 D_80049148;

void loading_index_main_folder(void) {
    if (D_80049148 == 0) {
        cd_index_folder_on_big_stack(&D_80048174, 6, 0);
        D_80049148 = 1;
    }
}
