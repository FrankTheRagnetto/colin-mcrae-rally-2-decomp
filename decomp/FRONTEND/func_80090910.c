/* menu_get_arcade_track_info_text - Gives the arcade track choice screen the fixed text it prints on the first line of the track details. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80099AE4;

s32 menu_get_arcade_track_info_text(s32 arg0) {
    return *((__typeof__(D_80099AE4) *)((char *)(__typeof__(D_80099AE4) *)((char *)&D_80099AE4 + (arg0 * 4))));
}
