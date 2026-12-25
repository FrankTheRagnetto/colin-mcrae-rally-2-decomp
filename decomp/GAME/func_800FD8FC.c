/* ai_get_rival_slowdown_interval - Gives how many ticks pass between one hold-back of the head-to-head rival and the next. */
#include "m2c_macros.h"
typedef int s32;
extern s32 D_800FD9C0[][2][2];
s32 race_get_first_lane_car(void);
s32 race_get_head_to_head_index(void);

s32 ai_get_rival_slowdown_interval(void) {
    return D_800FD9C0[race_get_head_to_head_index()][1 - race_get_first_lane_car()][0];
}
