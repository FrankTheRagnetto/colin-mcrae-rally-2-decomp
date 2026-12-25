/* menu_set_service_time_left - Sets how much service time a player still has, after a repair or a set-up change is made or undone. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007BF7C;

void menu_set_service_time_left(s32 arg0, s32 arg1) {
    *((__typeof__(D_8007BF7C) *)((char *)(__typeof__(D_8007BF7C) *)((char *)&D_8007BF7C + (arg0 * 4)))) = arg1;
}
