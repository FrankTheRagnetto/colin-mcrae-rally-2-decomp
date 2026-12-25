/* cam_copy_car_pose - Copies the car's main position and direction, for cameras to follow. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x6F0]; void *unk6F0; } Car;
extern Car *D_800DE5D0[];
void math_get_matrix(void *, void *);

void *cam_copy_car_pose(void *arg0, u8 arg1) {
    math_get_matrix(arg0, D_800DE5D0[arg1]->unk6F0);
    return arg0;
}
