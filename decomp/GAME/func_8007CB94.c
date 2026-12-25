/* cam_get_motion - Works out how far a player's camera has moved since the last tick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z, pad; } Vec;
extern u8 D_800DABAC[];
extern u8 D_800DACEC[];
void math_get_matrix_position(void *, void *);

void cam_get_motion(Vec *arg0, s32 arg1) {
    struct { Vec sp10; Vec sp20; } sf;
    s32 temp_s0;

    temp_s0 = (arg1 & 0xFF) * 0x54;
    math_get_matrix_position(&sf.sp20, temp_s0 + D_800DABAC);
    math_get_matrix_position(&sf.sp10, temp_s0 + D_800DACEC);
    arg0->x = sf.sp10.x - sf.sp20.x;
    arg0->y = sf.sp10.y - sf.sp20.y;
    arg0->z = sf.sp10.z - sf.sp20.z;
}
