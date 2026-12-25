/* race_get_record_split - Gives the record holder's time at a given checkpoint of the stage or circuit being driven. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800505D4;

s32 race_get_record_split(s32 arg0) {
    return *((__typeof__(D_800505D4) *)((char *)&D_800505D4 + (arg0 * 4)));
}
