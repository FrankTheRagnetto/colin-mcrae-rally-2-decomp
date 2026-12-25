/* text_draw_title_part - Writes one part of a screen title in the big font, adds a thin upright line after it unless it is the last part, and says where the next part should start. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RC;
typedef struct { s16 a, b, w, h; u8 p[0x30]; s32 f38; } SC;
extern SC *D_80049A00;
extern u8 D_800D6BA4[];
extern RC D_800DA278;
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void gfx_draw_color_box(s32 *, RC *, u8 *, s32);

s32 text_draw_title_part(s32 arg0, s32 arg1, u8 *arg2, u8 arg3) {
    s32 x = arg0;
    text_draw_string(2, arg2, arg0, arg1, D_800D6BA4, 0x11);
    if (!arg3) {
        x += text_measure_width(2, arg2) + D_80049A00->w / 64;
        D_800DA278.x = x;
        D_800DA278.y = D_80049A00->h * 0xC8 / 480;
        D_800DA278.w = 2;
        D_800DA278.h = D_80049A00->h / 8;
        gfx_draw_color_box(&D_80049A00->f38, &D_800DA278, D_800D6BA4, 0);
        x += D_80049A00->w / 64;
    }
    return x;
}
