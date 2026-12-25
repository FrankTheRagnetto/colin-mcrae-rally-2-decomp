/* race_check_car_timing - For one car, checks whether it has just passed a timing point, completed a lap or finished, and records whichever happened. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_check_car_timing(s32 arg0) {
    if (race_has_car_changed_point() & 0xFF) {
        if (race_is_checkpoint_passed_now(arg0) & 0xFF) {
            race_note_checkpoint_pass(arg0);
        }
        if (race_is_start_line_crossed_now(arg0) & 0xFF) {
            race_record_lap(arg0);
        }
        if (race_has_car_finished(arg0) & 0xFF) {
            race_record_finish(arg0);
        }
    }
}
