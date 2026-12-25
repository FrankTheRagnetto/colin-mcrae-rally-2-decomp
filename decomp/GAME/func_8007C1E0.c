/* cam_start_view - Sets up a camera when a view is chosen: chase, custom chase, cockpit, fixed on the car, looking back, or trackside, each with its own starting position. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 unk0; s32 unk4; u8 pad[0x4C]; } E;
typedef struct { u8 pad[0xABA]; u8 unkABA; u8 unkABB; } C;
typedef struct { u8 unk0; u8 unk1; u8 unk2; } A;
extern E D_800DAA54[];
extern u8 D_800DACD4[];
extern E D_800DACE4[];
extern C *D_800DE5D0[];
void *cam_get_follow_pose(u8);
void *cam_copy_car_body_pose(void *, u8);
void cam_start_trackside_view(void *, void *, s32);
void cam_start_chase_view();
void cam_start_cockpit_view();
void cam_start_on_car_view();

void cam_start_view(A *arg0, s32 arg1, s32 arg2) {
    s32 sp10[12];
    u8 s1 = arg0->unk2;
    u8 s4 = arg0->unk1;
    C *c = D_800DE5D0[s1];
    void *t;
    s32 v;

    cam_copy_car_body_pose(sp10, s1);
    switch (arg1) {
    case 6:
        cam_start_chase_view(arg0, cam_get_follow_pose(s1), 3);
        break;
    case 4:
        cam_start_chase_view(arg0, cam_get_follow_pose(s1), 0);
        break;
    case 5:
        cam_start_chase_view(arg0, cam_get_follow_pose(s1), 4);
        break;
    case 3:
        t = cam_get_follow_pose(s1);
        if (D_800DACE4[s4].unk4 != 8) {
            v = D_800DAA54[s4 * 2 + D_800DACD4[s4]].unk4;
        } else {
            v = 8;
        }
        cam_start_cockpit_view(arg0, t, v, c->unkABB);
        break;
    case 2:
        cam_start_on_car_view(arg0, sp10, c->unkABA, 0);
        break;
    case 10:
        cam_start_on_car_view(arg0, sp10, c->unkABA, 2);
        break;
    case 1:
        cam_start_on_car_view(arg0, sp10, c->unkABA, 1);
        break;
    case 7:
        cam_start_trackside_view(arg0, cam_get_follow_pose(s1), arg2);
        break;
    }
}
