/* race_pick_special_rival_car - Picks at random a car for the arcade rivals from the same small group as the player's (three cars in one group, four in the other), never one of the two cars it is told to avoid. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8009A7F0[];
extern s32 D_8009A7FC;
s32 rand(void);

s32 race_pick_special_rival_car(s32 arg0, s32 arg1) {
    s32 i;

    if (arg0 == 19 || arg0 == 17 || arg0 == 18) {
        for (i = 0; i < 3; i++) {
            D_8009A7F0[i] = 0;
        }
        D_8009A7F0[arg0 - 17] = 1;
        D_8009A7F0[arg1 - 17] = 1;
        D_8009A7FC = rand() % 3;
        while (D_8009A7F0[D_8009A7FC] == 1) {
            D_8009A7FC = rand() % 3;
        }
        return D_8009A7FC + 17;
    } else {
        for (i = 0; i < 4; i++) {
            D_8009A7F0[i] = 0;
        }
        D_8009A7F0[arg0 - 12] = 1;
        D_8009A7F0[arg1 - 12] = 1;
        D_8009A7FC = rand() % 4;
        while (D_8009A7F0[D_8009A7FC] == 1) {
            D_8009A7FC = rand() % 4;
        }
        return D_8009A7FC + 12;
    }
}
