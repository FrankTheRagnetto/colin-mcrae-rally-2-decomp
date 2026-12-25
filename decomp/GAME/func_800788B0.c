/* cam_get_custom_follow_time - Tells how slowly a player's adjustable chase camera swings round behind the car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_800DA6C8[];

s32 cam_get_custom_follow_time(u8 arg0) {
    return D_800DA6C8[arg0];
}
