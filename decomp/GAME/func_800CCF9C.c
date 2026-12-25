/* race_mark_driver_done - Marks a driver as having finished, so no more of their times are filed. */
typedef unsigned char u8; typedef int s32;
extern u8 D_800E2B70[];

void race_mark_driver_done(s32 arg0) {
    D_800E2B70[arg0] = 1;
}
