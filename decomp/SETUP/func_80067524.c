/* menu_get_service_time_allowed - Tells the total service time a player was given, in minutes: 60. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007BF8C;

s32 menu_get_service_time_allowed(s32 arg0) {
    return *((__typeof__(D_8007BF8C) *)((char *)(__typeof__(D_8007BF8C) *)((char *)&D_8007BF8C + (arg0 * 4))));
}
