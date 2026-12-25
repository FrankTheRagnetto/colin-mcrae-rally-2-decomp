/* menu_load_difficulty_names - Fetches the names of the three difficulty levels again in the current language, so the menus have them ready. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009AE64;

void menu_load_difficulty_names(void) {
    M2C_FIELD(&D_8009AE64, s32 *, 0) = text_get_string(0xB9);
    M2C_FIELD(&D_8009AE64, s32 *, 4) = text_get_string(0xBA);
    M2C_FIELD(&D_8009AE64, s32 *, 8) = text_get_string(0xBB);
}
