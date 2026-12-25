/* cam_snap_to_car - Puts a player's camera straight in place on the car with no gentle movement, for example at the start or after the car is put back on the road. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 p0[0x50]; s32 x50; } Rec;
extern u8 D_800DAA40[];
extern Rec D_800DAA54[];
extern u8 D_800DACD4[];
void cam_update_follow_pose(u8);
void cam_snap_view(Rec *);
s32 cam_get_view_kind(u8);

void cam_snap_to_car(u8 arg0) {
    u8 a;
    u8 b;

    a = D_800DACD4[arg0] + arg0 * 2;
    b = arg0 * 2 + 1 - D_800DACD4[arg0];
    cam_update_follow_pose(arg0);
    cam_snap_view(&D_800DAA54[a]);
    D_800DAA54[a].x50 = 0;
    if (cam_get_view_kind(arg0) == 8) {
        cam_snap_view(&D_800DAA54[b]);
        D_800DAA54[b].x50 = 0;
    }
    D_800DAA40[arg0] = 1;
}
