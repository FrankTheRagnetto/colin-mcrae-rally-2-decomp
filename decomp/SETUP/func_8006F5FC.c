/* menu_service_get_main - Gives the main menu of the service area to the pieces that need to know what is selected. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007C200;

M2C_UNK *menu_service_get_main(void) {
    return &D_8007C200;
}
