/* cam_leave_trackside_view - When leaving the trackside view, if that camera was really one fixed to the car, makes the car body visible again. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef struct { s16 unk0; s16 id; u8 pad[0x68]; } T;
extern s32 D_800DAEB4[];
extern T *D_800DAEC4;
void cam_leave_on_car_view();

void cam_leave_trackside_view(u8 *arg0, s32 arg1) {
    s16 v = D_800DAEC4[D_800DAEB4[*arg0]].id;

    if (v >= 0x3F5 && v < 0x40B) {
        cam_leave_on_car_view(arg0, arg1);
    } else if (v < -0x3F5) {
        if (v >= -0x40B) {
            cam_leave_on_car_view(arg0, arg1);
        }
    }
}
