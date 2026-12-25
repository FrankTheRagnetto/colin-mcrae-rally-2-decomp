/* menu_service_choose_save - Reacts to the save choice in the service area: shows all text at once and starts saving the rally three screen refreshes later. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80077C3C;

void menu_service_choose_save(void) {
    menu_finish_all_effects();
    D_80077C3C = 3;
}
