/* car_get_rival_car - Tells which car a computer driver uses: a fixed list in rallies, the car already chosen for that place in arcade races. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern u8 D_80049950[];
u8 race_get_game_mode(void);
u8 func_80080580(u32);

s32 car_get_rival_car(u32 arg0) {
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7) {
        if (arg0 < 6) {
            return func_80080580(arg0);
        }
        return 0;
    }
    if (arg0 < 0xF) {
        return D_80049950[arg0];
    }
    return 0;
}
