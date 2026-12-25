/* hud_draw_knockout_entry - Draws one driver's box in the knockout table, with name and time. While the table is appearing the box grows from nothing and the words are left out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p0; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern u8 D_800D7260;
extern u8 D_800E18F8;
extern s32 D_800E18FC;
s32 math_mul_fixed(s32, s32);
void text_draw_string(s32, s8 *, s16, s16, s32, s32);
s8 *text_to_uppercase(s8 *);
u8 menu_is_slide_running(u8 *);
s8 *race_get_knockout_driver_name(s32, s32);
s8 *race_format_knockout_time(s32, s32, u8);
void menu_draw_knockout_box(Rect *, s32, s32, u8);

void hud_draw_knockout_entry(s32 arg0, s32 arg1, Rect *arg2, s32 arg3, s32 arg4, u8 arg5, u8 arg6, s32 arg7, u8 arg8) {
    Rect r;

    if (menu_is_slide_running(&D_800E18F8) || arg8) {
        r.x = arg2->x;
        r.y = arg2->y;
        r.w = math_mul_fixed(arg2->w << 16, D_800E18FC) >> 16;
        r.h = math_mul_fixed(arg2->h << 16, D_800E18FC) >> 16;
        menu_draw_knockout_box(&r, arg3, arg4, 0);
    } else {
        r.x = arg2->x;
        r.y = arg2->y;
        r.w = arg2->w;
        r.h = arg2->h;
        menu_draw_knockout_box(&r, arg3, arg4, arg5);
        text_draw_string(0, text_to_uppercase(race_get_knockout_driver_name(arg1, arg0)), arg2->x + D_80049A00->w * 84 / 640, arg2->y + D_80049A00->h * 16 / 480, arg7, 0x14);
        text_draw_string(D_800D7260, text_to_uppercase(race_format_knockout_time(arg1, arg0, arg6)), arg2->x + D_80049A00->w * 84 / 640, arg2->y + D_80049A00->h * 36 / 480, arg7, 0x14);
    }
}
