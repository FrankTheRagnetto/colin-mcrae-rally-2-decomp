/* race_record_driver_split - For one driver, files the time if they have just passed a checkpoint, and marks them as done if they have finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_record_driver_split(s32 arg0, M2C_UNK arg1) {
    if (race_is_checkpoint_passed_now() & 0xFF) {
        race_store_split_time(arg0, arg1);
    }
    if (race_has_car_finished(arg0) & 0xFF) {
        race_mark_driver_done(arg0, arg1);
    }
}
