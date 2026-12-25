/* trk_get_stage_hour - Gives the clock time at the start or end of any stage of any rally, written as hours and minutes. */
typedef int s32; typedef unsigned char u8;
extern u8 D_80049260[][11][2];

s32 trk_get_stage_hour(s32 arg0, s32 arg1, u8 arg2) {
    return D_80049260[arg0][arg1][arg2] * 100;
}
