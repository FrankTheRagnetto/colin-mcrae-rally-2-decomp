/* car_load_service_models - Loads the car of every player for display in the service area. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void car_load_service_models(void) {
    s32 var_s0;

    var_s0 = 0;
loop_1:
    if (var_s0 < (race_get_player_count() & 0xFF)) {
        menu_load_service_car(var_s0);
        var_s0 += 1;
        goto loop_1;
    }
}
