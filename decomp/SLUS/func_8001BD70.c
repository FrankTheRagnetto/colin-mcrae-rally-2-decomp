/* loading_index_setup_and_sounds - Notes once where the files of the pre-stage screens and the sound files sit on the disc. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800481A4;
extern M2C_UNK D_800481B0;
extern u8 D_8004914C;

void loading_index_setup_and_sounds(void) {
    if (D_8004914C == 0) {
        cd_index_folder_on_big_stack(&D_800481A4, 6, 0);
        cd_index_folder_on_big_stack(&D_800481B0, 6, 0);
        D_8004914C = 1;
    }
}
