/* cam_get_follow_pose - Gives the car position and direction a camera should follow: the prepared copy for a player's car, or the car model's own for any other car. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u8 b[0x30]; } M;
typedef struct { u8 pad[0x6DC]; u8 *unk6DC; } P;
extern M D_800DAC54[];
extern P *D_800DE5D0[];
u8 race_get_view_count();

void *cam_get_follow_pose(u8 arg0) {
    if (arg0 >= race_get_view_count()) {
        return D_800DE5D0[arg0]->unk6DC + 0x48;
    }
    return &D_800DAC54[arg0];
}
