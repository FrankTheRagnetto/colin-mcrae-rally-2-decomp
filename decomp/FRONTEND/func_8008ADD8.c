/* menu_pick_arcade_time_trial_car - Stores the car picked for an arcade time trial. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 a; u8 pad[3]; } E;
extern E D_8009B530[];
extern u8 D_8009B588;
s32 race_get_player_count(void);

void menu_pick_arcade_time_trial_car(s8 *arg0) {
    s32 n = race_get_player_count() - 1;

    race_set_player_car((n - D_8009B588) & 0xFF, D_8009B530[arg0[7]].a);
    ai_choose_rival_cars();
}
