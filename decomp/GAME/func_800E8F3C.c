/* race_get_finisher_at_place - Tells which car finished in a given place, counting from 0, or minus one for a place that does not exist. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern struct { u8 pad[0x2FA]; s8 t[6]; } race_order_data;

s32 race_get_finisher_at_place(u32 arg0) {
    if (arg0 < 6) {
        return race_order_data.t[arg0];
    }
    return -1;
}
