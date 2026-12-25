/* race_check_time_gap_win - In a two-driver race won by opening a time gap, ends the race as soon as the driver behind is later than the chosen number of seconds. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 unk0; s16 time; s16 unk4; u8 on; s8 state; s8 car; } Race;
extern Race D_800E9C28;
s32 race_get_duel_rule(void);
s32 race_get_winning_time_gap(void);

void race_check_time_gap_win(s32 arg0) {
    s32 n = race_get_duel_rule();

    if (n == 1 && D_800E9C28.on != 0 && arg0 != D_800E9C28.car && D_800E9C28.time > race_get_winning_time_gap() * 100) {
        D_800E9C28.state = n;
        race_record_finish(D_800E9C28.car);
        race_record_finish(n - D_800E9C28.car);
    }
}
