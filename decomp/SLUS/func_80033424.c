/* trk_is_square_visible - Says whether a map square is among those seen in the current view, so that things standing on hidden squares are not drawn; a number outside the map counts as visible. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern u32 D_80049E98;
extern u32 D_800583D0[];

s32 trk_is_square_visible(s32 arg0) {
    u32 v;
    if (arg0 >= 0 && arg0 < D_80049E98) {
        v = D_800583D0[arg0 >> 5];
        if (!(v & (1 << (arg0 & 31)))) {
            return 0;
        }
    }
    return 1;
}
