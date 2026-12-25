/* menu_choose_weather - Stores the weather picked for the stage; the first line leaves it to the game, which draws it at random from the kinds that rally can have. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
void menu_request_page(s32);
void * menu_get_start_race_page(void);
void menu_choose_weather(s32 arg0, void *arg1) {
    s32 a;
    s32 b;

    b = M2C_FIELD(arg1, s16 *, 8);
    if (b == -1) {
        a = 0;
        b = 0;
    } else {
        a = 1;
    }
    race_set_fixed_weather(a, b);
    menu_request_page((s32)menu_get_start_race_page());
}
