/* car_get_model_info - Gives the record of the 3D model loaded for a car: which car it is, its main and body models, and the detail version used. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DAF58;

void *car_get_model_info(s32 arg0) {
    return (__typeof__(D_800DAF58) *)((char *)(__typeof__(D_800DAF58) *)((char *)&D_800DAF58 + (arg0 * 0x10)));
}
