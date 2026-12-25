/* car_get_file_name - Gives the disc file name of a car model from its number. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800491CC;

s32 car_get_file_name(s32 arg0) {
    return *((__typeof__(D_800491CC) *)((char *)&D_800491CC + (arg0 * 4)));
}
