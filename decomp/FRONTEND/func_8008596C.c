/* menu_set_edited_player - Sets which player's driver profile the name and detail pages will fill in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009883C;

void menu_set_edited_player(s32 arg0) {
    D_8009883C = arg0;
}
