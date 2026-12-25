/* gfx_pick_stage_lights - Chooses the sky and light settings for the start and for the end of the stage from their two clock times. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
s32 gfx_pick_light_for_time(u16, s32, s32);
void gfx_pick_stage_lights(u16 arg0, u16 arg1, s32 arg2, s32 *arg3, s32 *arg4) {
    s32 a;
    s32 b;
    a = gfx_pick_light_for_time(arg0, 0, arg2);
    b = gfx_pick_light_for_time(arg1, 1, arg2);
    *arg3 = a;
    *arg4 = b;
}
