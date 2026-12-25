/* trk_get_stage_fog_flag - Finds the yes/no mark that says whether a stage is driven in fog. */
typedef unsigned char u8; typedef int s32;
extern u8 D_80050484[];

u8 *trk_get_stage_fog_flag(s32 arg0) {
    return arg0 + D_80050484;
}
