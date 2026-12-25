/* cam_get_slot_trackside_spot - Tells which trackside camera a given camera slot is using. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DAEB4;

s32 cam_get_slot_trackside_spot(u8 *arg0) {
    return *((__typeof__(D_800DAEB4) *)((char *)(__typeof__(D_800DAEB4) *)((char *)&D_800DAEB4 + (*arg0 * 4))));
}
