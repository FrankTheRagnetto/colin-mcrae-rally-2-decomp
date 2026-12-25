/* race_get_rally_time - Gives a competitor's total rally time in hundredths of a second. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800506C0;

void race_get_rally_time(s32 arg0) {
    race_time_to_hundredths(((struct { u8 p[32]; s32 a[1]; } *)&D_800506C0)->a[arg0]);
}
