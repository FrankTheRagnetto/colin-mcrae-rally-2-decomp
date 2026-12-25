/* race_setup_checkpoints - When a stage is loaded, prepares the checkpoints, the number of cars and the number of laps; the third arcade mode gets no lap limit. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 unk0; s32 unk4; u8 pad8[0x3D]; u8 unk45; } S;
extern S D_800E2530;
extern u8 D_800E2575;
void race_place_checkpoints(void);
u8 race_get_car_count(void);
u8 race_get_lap_count(void);
u8 race_is_duel_rule_on(void);
s32 race_get_duel_rule(void);
s32 race_get_laps_to_lead(void);
u8 race_get_game_mode(void);

void race_setup_checkpoints(void) {
    race_place_checkpoints();
    D_800E2530.unk45 = 0;
    D_800E2530.unk0 = race_get_car_count();
    D_800E2530.unk4 = race_get_lap_count();
    if (race_is_duel_rule_on() != 0 && race_get_duel_rule() == 2) {
        D_800E2530.unk4 = race_get_laps_to_lead() * 2;
    }
    if (race_get_game_mode() == 7) {
        D_800E2575 = 1;
    }
}
