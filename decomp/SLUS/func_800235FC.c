/* save_copy_arcade_record - Copies one line of the best arcade series results over another, used to move lines down when a new one is inserted. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void save_copy_arcade_record(void *arg0, void *arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    strcpy();
    temp_v0 = (M2C_FIELD(arg0, s32 *, 4) & ~0x3F) | (M2C_FIELD(arg1, s32 *, 4) & 0x3F);
    M2C_FIELD(arg0, s32 *, 4) = temp_v0;
    temp_v0_2 = (temp_v0 & ~0x40) | (M2C_FIELD(arg1, s32 *, 4) & 0x40);
    M2C_FIELD(arg0, s32 *, 4) = temp_v0_2;
    temp_v0_3 = (temp_v0_2 & 0xFFFF03FF) | (M2C_FIELD(arg1, s32 *, 4) & 0xFC00);
    M2C_FIELD(arg0, s32 *, 4) = temp_v0_3;
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((temp_v0_3 & ~0x380) | (M2C_FIELD(arg1, s32 *, 4) & 0x380));
    M2C_FIELD(arg0, s32 *, 8) = (s32) M2C_FIELD(arg1, s32 *, 8);
}
