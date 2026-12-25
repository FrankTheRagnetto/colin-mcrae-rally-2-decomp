/* gfx_draw_color_box - Draws a plain coloured rectangle, solid or see-through, in front of or behind what is already drawn; the menus use it for bars, frames and panels. */
typedef unsigned char u8; typedef int s32;
extern s32 gfx_draw_filled_box(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u8 gfx_draw_color_box(s32 arg0, s32 arg1, s32 arg2) {
    return gfx_draw_filled_box(arg0, arg1, arg2, 0);
}
