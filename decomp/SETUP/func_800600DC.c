/* trk_get_stage_info_name - Gives the piece of text, probably the stage's name, shown on the stage information panel of the service area. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80075B7C[];

s32 trk_get_stage_info_name(s32 arg0, s32 arg1) {
    s32 *p = D_80075B7C;

    return *(s32 *)((arg0 * 11 + arg1) * 4 + (u32)p);
}
