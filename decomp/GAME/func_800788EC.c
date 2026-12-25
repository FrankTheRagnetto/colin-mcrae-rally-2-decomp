/* cam_get_chase_offset - Gives how far behind and above the car a chase camera sits: from the fixed list, or the player's own setting. */
typedef int s32; typedef unsigned char u8;
typedef struct { s32 x, y, z; } V3;
extern V3 D_800D6E08[];
extern u8 D_800DA6B8[];
extern V3 D_800DA6F8[];

void cam_get_chase_offset(V3 *arg0, u8 *arg1) {
    u8 i = D_800DA6B8[arg1[0]];

    if (i == 4) {
        *arg0 = D_800DA6F8[arg1[1]];
    } else {
        *arg0 = D_800D6E08[i];
    }
}
