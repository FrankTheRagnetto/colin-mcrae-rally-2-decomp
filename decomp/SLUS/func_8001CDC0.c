/* save_get_settings_block - Hands back the whole block of saved settings, records and unlocks, so that it can be read from or written to the memory card. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8004C64C;

M2C_UNK *save_get_settings_block(void) {
    return &D_8004C64C;
}
