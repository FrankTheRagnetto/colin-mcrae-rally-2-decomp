/* cam_set_custom_offset - Stores the distance and height a player chose for the adjustable chase camera, and works out where the camera really goes: farther back brings its height closer to 2 units. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } Vec;
extern Vec D_800DA6D8[];
extern Vec D_800DA6F8[];
s32 math_div_fixed(s32, s32);
s32 math_mul_fixed(s32, s32);
s16 cam_get_custom_tilt(u8);
void cam_set_custom_tilt(u8, s32);

void cam_set_custom_offset(u8 arg0, Vec *arg1) {
    Vec *a;
    Vec *b;
    s32 lo;

    a = D_800DA6D8;
    a += arg0;
    *a = *arg1;
    b = &D_800DA6F8[arg0];
    *b = *a;
    lo = 0x50000;
    b->y = 0x20000 - math_mul_fixed(0x10000 - math_mul_fixed(math_div_fixed(a->z - lo, 0x50000), 0xCCCC), 0x20000 - b->y);
    b->z = -b->z;
    cam_set_custom_tilt(arg0, cam_get_custom_tilt(arg0));
}
