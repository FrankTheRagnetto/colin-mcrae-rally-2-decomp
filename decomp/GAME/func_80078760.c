/* cam_reset_custom_view - Puts a player's adjustable chase camera back to its standard setting: 1.5 high, 6.5 behind, a tilt of about 4 degrees and a medium follow speed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } Vec;
void cam_set_custom_offset(u8, Vec *);
void cam_set_custom_tilt(u8, s32);
void cam_set_custom_follow_time(u8, s32);

void cam_reset_custom_view(u8 arg0) {
    Vec v;

    v.x = 0;
    v.y = 0x18000;
    v.z = 0x68000;
    cam_set_custom_offset(arg0, &v);
    cam_set_custom_tilt(arg0, 0x2D);
    cam_set_custom_follow_time(arg0, 0xE0000);
}
