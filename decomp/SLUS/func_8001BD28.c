/* loading_index_movies_folder - Notes once where the video files sit on the disc. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80048198;
extern M2C_UNK D_80049148;

void loading_index_movies_folder(void) {
    if (M2C_FIELD(&D_80049148, u8 *, 3) == 0) {
        cd_index_folder_on_big_stack(&D_80048198, 6, 0);
        M2C_FIELD(&D_80049148, u8 *, 3) = 1U;
    }
}
