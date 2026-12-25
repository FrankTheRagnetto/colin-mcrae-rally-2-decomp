/* menu_update_car_choice_strip - Keeps the strip of car names sliding on the car choice page and on the gearbox page that follows it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009B078;

void menu_update_car_choice_strip(void) {
    menu_slide_title(&D_8009B078);
}
