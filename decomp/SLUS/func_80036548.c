/* gfx_draw_picture_at - Draws a whole flat picture at a given place on the screen, not mirrored; the car choice screens use it for the three pieces of the car photo. */
typedef int s32;
s32 gfx_draw_picture_flipped(s32, s32, s32, s32, s32, s32);

s32 gfx_draw_picture_at(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return gfx_draw_picture_flipped(arg0, arg1, arg2, arg3, 0, arg4);
}
