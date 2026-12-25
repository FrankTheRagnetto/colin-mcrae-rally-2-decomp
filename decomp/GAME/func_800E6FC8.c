/* ai_reset_rival_state - Resets everything the rivals need before a race: their network constants, who drives each car, their starting revs and the car count. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void ai_reset_rival_state(void) {
    ai_init_network_bias();
    ai_unassign_rival_pads();
    ai_set_rival_start_revs(0, 0);
    ai_store_car_count();
}
