/* menu_service_set_shown_time - Stores the repair time to show on the service clock while it rolls towards the real value. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8007C1FC;

void menu_service_set_shown_time(s32 arg0) {
    D_8007C1FC = arg0;
}
