/* hud_update_position_rows - Updates which three positions the race screen would list and the player's current position in races with other cars; in this version it always picks the first three. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 f0, f4; u8 pad[0x40]; } Rec;
extern Rec D_800E1200[];
extern u8 D_800E147C;
extern s32 D_800E1480[][3];
extern u8 D_800E14A8[];
extern s32 D_800E14B4[];
u8 race_get_game_mode(void);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_is_checkpoint_passed_now(s32);
u8 race_is_lap_completed_now(s32);
s32 race_get_car_position(s32);
s32 race_get_split_position(s32);

void hud_update_position_rows(s32 arg0) {
    s32 i, n;

    if (race_is_arcade() || race_is_super_special_stage()) {
        for (i = 0; i < 3; i++) {
            if (D_800E14B4[i] > 0) {
                D_800E14B4[i]--;
            }
        }
        if (D_800E147C != 0) {
            for (i = 0; i < 3; i++) {
                D_800E1480[arg0][i] = -1;
            }
            n = race_get_split_position(arg0);
            D_800E1200[arg0].f4 = n;
            if (n != -1) {
                if (n > 0) {
                    if (n < 5) {
                        D_800E1480[arg0][0] = n - 1;
                        D_800E1480[arg0][1] = n;
                        D_800E1480[arg0][2] = n + 1;
                    } else {
                        D_800E1480[arg0][0] = n - 2;
                        D_800E1480[arg0][1] = n - 1;
                        D_800E1480[arg0][2] = n;
                    }
                } else {
                    D_800E1480[arg0][0] = n;
                    D_800E1480[arg0][1] = n + 1;
                    D_800E1480[arg0][2] = n + 2;
                }
            }
        } else {
            for (i = 0; i < 3; i++) {
                D_800E1480[arg0][i] = i;
            }
            D_800E1200[arg0].f4 = race_get_car_position(arg0);
        }
    }
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6) {
        race_is_lap_completed_now(arg0);
    } else if (race_is_checkpoint_passed_now(arg0)) {
        D_800E14A8[arg0] = 0x4B;
    }
}
