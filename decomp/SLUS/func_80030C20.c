/* gfx_free_model - Takes a 3D model out of a list and gives its memory back. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80049E28;

void gfx_free_model(s32 arg0) {
    sys_list_remove(&D_80049E28, arg0);
    sys_free_memory(arg0);
}
