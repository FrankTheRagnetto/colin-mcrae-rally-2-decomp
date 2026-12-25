/* car_get_start_position - Gives the spot on the ground where a given car starts the stage. */
#include "m2c_macros.h"
typedef int s32;
extern s32 D_800DAF38[];
extern s32 D_800DAF44;
void race_get_start_position(s32, s32, s32 *);

s32 *car_get_start_position(s32 arg0) {
    race_get_start_position(arg0, D_800DAF44, D_800DAF38);
    return D_800DAF38;
}
