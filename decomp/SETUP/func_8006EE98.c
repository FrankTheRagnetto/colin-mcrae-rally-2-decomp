/* menu_confirm_service_done - When the player confirms the fourth page of the service area, ends their turn there: the next player follows, or the game goes on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80077C34;

void menu_confirm_service_done(void) {
    menu_finish_all_effects();
    D_80077C34 = 1;
}
