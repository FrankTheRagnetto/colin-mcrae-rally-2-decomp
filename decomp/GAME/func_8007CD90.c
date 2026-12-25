/* cam_set_draw_distance - Sets how far into the distance the stage is drawn for one player's view. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
extern s32 D_800DACB4[];
void cam_set_draw_distance(u8 arg0, s32 arg1) {
    D_800DACB4[arg0] = arg1;
}
