/* trk_is_object_standing - Tells whether a knock-down roadside object is still standing for a given car. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern s32 D_800DEAC4;
extern u8 *D_800DEADC;
extern s32 D_800DEAE4;

s32 trk_is_object_standing(s32 *arg0, s32 arg1) {
    s32 n;

    n = (u32)(*arg0 - D_800DEAE4) >> 3;
    if (n < D_800DEAC4 && n >= 0) {
        s32 mask = 1 << arg1;
        return (D_800DEADC[n] & mask) != 0;
    }
    return 0;
}
