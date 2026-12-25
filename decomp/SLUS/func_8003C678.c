/* gfx_get_light_by_index - Finds a light of the 3D scene by its place in the list; used to add up all the lights when a 3D file is prepared. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8004B2C8;

void gfx_get_light_by_index(s32 arg0) {
    sys_list_get_nth(&D_8004B2C8, arg0);
}
