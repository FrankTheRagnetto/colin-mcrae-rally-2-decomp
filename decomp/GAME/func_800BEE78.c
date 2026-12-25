/* trk_restore_knocked_object - Puts one knocked-down roadside object back on its feet for one car, freeing its place for another. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void trk_restore_knocked_object(void **arg0, M2C_UNK arg1) {
    void *temp_a0;

    if (!(trk_is_object_standing(&arg0) & 0xFF)) {
        trk_set_object_standing(&arg0, arg1, 1);
        if ((M2C_FIELD(car_get(arg1), u8 *, 0xB1C) == 0) && (race_get_view_count() == 1)) {
            temp_a0 = *arg0;
            M2C_FIELD(temp_a0, s32 *, 8) = (s32) (M2C_FIELD(temp_a0, s32 *, 8) + 0x03E80000);
        }
    }
}
