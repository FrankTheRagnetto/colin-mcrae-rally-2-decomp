/* car_check_two_sided_wall - Tells whether a car is close enough to the line of a wall that is solid from both sides, and from which side it is coming. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 pad0[0x2B0]; V3 pos; } Car;
extern Car *D_800DA5B8;
extern u8 D_800DA5C4;
extern s32 D_800DA5F0;
extern s32 D_800DA5F4;
extern s32 D_800DA600;
extern V3 D_800DA60C;
extern V3 D_800DA62C;

s32 car_check_two_sided_wall(void) {
    V3 v;
    s32 d = math_mul_fixed(D_800DA5F0, D_800DA62C.x) + math_mul_fixed(D_800DA5F4, D_800DA62C.z);
    if ((d >= 0 && D_800DA600 < d) || (d < 0 && D_800DA600 < -d)) return 0;
    v.x = D_800DA60C.x - D_800DA5B8->pos.x;
    v.y = D_800DA60C.y - D_800DA5B8->pos.y;
    v.z = D_800DA60C.z - D_800DA5B8->pos.z;
    if (math_dot_product(&D_800DA62C, &v) >= 0) {
        D_800DA5C4 = 1;
    } else {
        D_800DA5C4 = 0;
    }
    return 1;
}
