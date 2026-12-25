/* menu_service_update_time_warning - Stops the flashing of the service clock three tenths of a second after it began. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80077C40;
extern s32 D_80077C44;

void menu_service_update_time_warning(void) {
    if ((D_80077C40 != 0) && ((u32) (sys_get_clock_hundredths() - D_80077C44) >= 0x1EU)) {
        D_80077C40 = 0;
        D_80077C44 = 0;
    }
}
