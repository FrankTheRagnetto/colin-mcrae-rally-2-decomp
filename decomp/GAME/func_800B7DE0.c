/* hud_draw_time_gap - Draws a time gap with one of two marks in front, depending on whether the driver is ahead or behind. (a best reading, not sure) */
typedef int s32; typedef unsigned char u8;
extern u8 D_8005B940[];
extern u8 D_8005B944[];
void hud_draw_time(s32, u8, u8, s32, s32, s32, s32, u8 *, u8);

void hud_draw_time_gap(s32 arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8, u8 arg9) {
    if (arg8) {
        hud_draw_time(arg0, arg2, arg3, arg4, arg5, arg6, arg7, D_8005B940, arg9);
    } else {
        hud_draw_time(arg0, arg2, arg3, arg4, arg5, arg6, arg7, D_8005B944, arg9);
    }
}
