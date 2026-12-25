/* hud_draw_moving_knockout_entry - Draws a winner's box, with name and time, sliding from its place in the knockout table to its place in the next round. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
extern Rect *D_80049A00;
extern u8 D_800D7260;
extern u8 D_800D7270[];
extern u8 D_800D7284[];
extern s32 D_800E18FC;
void text_draw_string(s32, s8 *, s16, s16, u8 *, s32);
s8 *text_to_uppercase(s8 *);
s8 *race_get_knockout_driver_name(s32, s32);
s8 *race_format_knockout_time(s32, s32, s32);
void menu_draw_knockout_box(Rect *, u8 *, u8 *, s32);
#define W (D_80049A00->w)
#define H (D_80049A00->h)

void hud_draw_moving_knockout_entry(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Rect r;
    s32 x, y;

    x = arg0 + (arg2 - arg0) * D_800E18FC / 0x10000;
    y = arg1 + (arg3 - arg1) * D_800E18FC / 0x10000;
    r.x = x;
    r.y = y;
    r.w = W * 86 / 640;
    r.h = H * 38 / 480;
    menu_draw_knockout_box(&r, D_800D7284, D_800D7270, 0);
    text_draw_string(0, text_to_uppercase(race_get_knockout_driver_name(arg5, arg4)), x + W * 84 / 640, y + H * 16 / 480, D_800D7270, 0x14);
    text_draw_string(D_800D7260, text_to_uppercase(race_format_knockout_time(arg5, arg4, 0)), x + W * 84 / 640, y + H * 36 / 480, D_800D7270, 0x14);
}
