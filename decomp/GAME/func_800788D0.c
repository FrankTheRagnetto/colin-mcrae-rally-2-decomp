/* cam_set_custom_follow_time - Stores how slowly a player's adjustable chase camera swings round behind the car; a bigger number is a lazier camera. */
typedef unsigned char u8; typedef int s32;
extern s32 D_800DA6C8[];
void cam_set_custom_follow_time(u8 arg0, s32 arg1) {
    D_800DA6C8[arg0] = arg1;
}
