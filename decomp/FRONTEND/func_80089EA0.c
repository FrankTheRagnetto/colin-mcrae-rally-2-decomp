/* menu_get_weather_page - Gives access to the menu page where the player picks the weather for a single stage, or leaves it to the game. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800A11FC;

M2C_UNK *menu_get_weather_page(void) {
    return &D_800A11FC;
}
