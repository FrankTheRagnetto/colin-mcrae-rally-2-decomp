/* trk_add_visible_square - Adds a map square to the list of squares to draw, unless it is already there; used so that the square the camera itself is in is always drawn. */
typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern u32 D_80049E98;
extern u32 D_80049E9C;
extern u16 D_80058380[];
extern u32 D_800583D0[];

void trk_add_visible_square(s32 arg0) {
    u32 i;

    if (arg0 >= 0 && arg0 < D_80049E98) {
        for (i = 0; i < D_80049E9C; i++) {
            if (D_80058380[i] == arg0) {
                return;
            }
        }
        D_80058380[D_80049E9C++] = arg0;
        D_800583D0[arg0 >> 5] |= 1 << (arg0 & 0x1F);
    }
}
