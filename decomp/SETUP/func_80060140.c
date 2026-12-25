/* car_copy_damage_for_repair - On entering the service area, copies each player's car damage to a working copy and clears the marks that say which parts have been repaired. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 b[0x12F]; } Prof;
extern Prof D_80078784[];
extern u8 D_80078C44[][12];
u8 race_get_player_count(void);
Prof *car_get_carried_state(s32);

void car_copy_damage_for_repair(void) {
    s32 i, j;

    for (i = 0; i < race_get_player_count(); i++) {
        Prof *p = &D_80078784[i];
        *p = *car_get_carried_state(i);
        for (j = 0; j < 12; j++) {
            D_80078C44[i][j] = 0;
        }
    }
}
