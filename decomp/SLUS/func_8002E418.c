/* gfx_update_view_matrix - If the camera has moved, works out again how the world must be turned and shifted to be seen from it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80056EA8;

void gfx_update_view_matrix(void *arg0) {
    if (M2C_FIELD(arg0, u16 *, 0xBA) & 1) {
        math_invert_matrix(&D_80056EA8, arg0 + 0x78);
    }
}
