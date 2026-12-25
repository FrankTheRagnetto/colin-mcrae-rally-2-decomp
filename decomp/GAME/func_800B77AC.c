/* hud_update_best_time_flash - Counts down the flash on freshly beaten times and keeps the best time of this session with its driver's name, by lap in arcade or at the finish of a stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 p[0x14]; s32 t; u8 q[0x30]; } L;
extern s32 D_800D71DC;
extern L D_800E1200[];
extern s8 D_800E146C[];
extern s8 D_800E1470[];
extern u8 D_800E14A0[];
extern s8 D_800E14AC[];
extern s8 D_800E14B0[];
extern s8 D_800E14CC[];
extern s8 D_800E14D0[];
u8 race_get_game_mode(void);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_get_current_turn(void);
u8 race_has_car_finished(s32);
void hud_check_lap_records(s32);
s32 race_get_player_driver_name(u8);
void sprintf(void *, s32);

void hud_update_best_time_flash(s32 arg0) {
    s32 t;

    if (D_800E14AC[arg0] == 0 || --D_800E14AC[arg0] == 0) {
        D_800E14B0[arg0] = 0;
        D_800E146C[arg0] = 0;
        D_800E14D0[arg0] = 0;
        D_800E1470[arg0] = 0;
        D_800E14CC[arg0] = 0;
    }
    if (race_is_arcade() || (race_is_super_special_stage() && race_get_game_mode() == 3)) {
        hud_check_lap_records(arg0);
    } else if (race_has_car_finished(arg0)) {
        t = D_800E1200[arg0].t;
        if (D_800D71DC == 0 || t < D_800D71DC) {
            D_800D71DC = t;
            sprintf(D_800E14A0, race_get_player_driver_name(race_get_current_turn() + arg0));
        }
    }
}

