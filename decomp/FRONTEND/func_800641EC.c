/* save_get_card_free_blocks - Tells how many blocks were free on a memory card when it was read; the two load screens ask for it but ignore the answer. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8004DA20;

s32 save_get_card_free_blocks(s32 arg0) {
    return *((__typeof__(D_8004DA20) *)((char *)(__typeof__(D_8004DA20) *)((char *)&D_8004DA20 + (arg0 * 4))));
}
