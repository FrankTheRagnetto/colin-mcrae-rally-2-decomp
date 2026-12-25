/* cam_move_trackside_zoom - Moves a trackside camera's zoom towards the wanted zoom by a limited step per tick. */
typedef int s32; typedef unsigned char u8;
extern s32 D_800DADB4[];
extern s32 D_800DADC4[];

void cam_move_trackside_zoom(u8 *arg0, s32 arg1) {
    u8 i = *arg0;
    s32 d = D_800DADC4[i] - D_800DADB4[i];
    s32 *p = &D_800DADB4[i];

    if ((d < 0 ? -d : d) < arg1) {
        *p = D_800DADC4[i];
    } else if (d > 0) {
        *p = D_800DADB4[i] + arg1;
    } else {
        *p = D_800DADB4[i] - arg1;
    }
}
