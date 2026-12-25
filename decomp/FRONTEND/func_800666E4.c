/* text_load_menu_texts - Prepares every line of text the menus use, 407 lines in each of 5 languages, and books its removal for when the menus close. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK CdMix_v2;
extern M2C_UNK D_800AB398;

void text_load_menu_texts(void) {
    text_build_line_table(5, 0x197, &D_800AB398);
    sys_register_cleanup(&CdMix_v2, 0);
}
