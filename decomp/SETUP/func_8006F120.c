/* menu_service_start_time_warning - Starts a short flash of the service clock and the chosen row, because there is not enough time left for that job. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80077C40;
extern s32 D_80077C44;

void menu_service_start_time_warning(void) {
    D_80077C40 = 1;
    D_80077C44 = sys_get_clock_hundredths();
}
