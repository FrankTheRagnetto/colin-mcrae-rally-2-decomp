/* menu_get_championship_players_page - Hands over the page that asks how many players take part in a championship. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009EBEC;

M2C_UNK *menu_get_championship_players_page(void) {
    return &D_8009EBEC;
}
