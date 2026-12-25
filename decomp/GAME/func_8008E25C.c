/* trk_skip_file_block - Steps over one block of the stage file without using it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void trk_skip_file_block(void) {
    cd_take_next_pack_item();
}
