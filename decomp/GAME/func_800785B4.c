/* cam_snap_chase_view - Puts a chase camera straight behind the car at once, with no gentle swing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DA718;
extern M2C_UNK D_800DA748;

void cam_snap_chase_view(u8 *arg0, M2C_UNK arg1) {
    math_get_matrix_y_axis((__typeof__(D_800DA718) *)((char *)(__typeof__(D_800DA718) *)((char *)&D_800DA718 + (*arg0 * 0xC))));
    math_get_matrix_x_axis((__typeof__(D_800DA748) *)((char *)(__typeof__(D_800DA748) *)((char *)&D_800DA748 + (*arg0 * 0xC))), arg1);
    cam_place_chase_view(arg0, arg1);
}
