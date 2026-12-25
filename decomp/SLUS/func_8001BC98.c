/* loading_index_cars_folder - Notes once where all the car files sit on the disc, subfolders included. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8004817C;
extern M2C_UNK D_80049148;

void loading_index_cars_folder(void) {
    if (M2C_FIELD(&D_80049148, u8 *, 1) == 0) {
        cd_index_folder_on_big_stack(&D_8004817C, 6, 1);
        M2C_FIELD(&D_80049148, u8 *, 1) = 1U;
    }
}
