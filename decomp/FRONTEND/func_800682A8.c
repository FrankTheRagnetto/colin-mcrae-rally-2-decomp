/* menu_draw_elapsed_time - Writes in the top right corner how long the menus have been open, as hours, minutes and seconds, with a label beside it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern void *D_80049A00;
u32 menu_get_elapsed_time(void);
void text_draw_string(s32, s32, s16, s16, void *, s32);
extern M2C_UNK D_80054B6C;
extern M2C_UNK D_8005B134;
extern M2C_UNK D_80091978;

void menu_draw_elapsed_time(void) {
    u32 temp_a2;
    u32 temp_ret;
    u32 temp_t0;

    temp_ret = menu_get_elapsed_time();
    temp_a2 = temp_ret / 360000;
    temp_t0 = temp_ret / 6000;
    sprintf(&D_80054B6C, &D_8005B134, temp_a2, temp_t0 - (temp_a2 * 0x3C), (temp_ret / 100) - (temp_t0 * 0x3C));
    text_draw_string(3, &D_80054B6C, ((M2C_FIELD(D_80049A00, s16 *, 4) * 0x21B) / 640), (s16) (((M2C_FIELD(D_80049A00, s16 *, 6) * 0x2E) / 480) + 6), &D_80091978, 0x11);
    text_draw_string(1, text_get_string(0x4E), ((M2C_FIELD(D_80049A00, s16 *, 4) * 0x217) / 640), (s16) (((M2C_FIELD(D_80049A00, s16 *, 6) * 0x2E) / 480) + 6), &D_80091978, 0x14);
}
