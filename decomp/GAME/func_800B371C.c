/* hud_reset_race_info - Prepares the race screen information for a new run: clears times and messages and sets the stand-in best time, 8 minutes in rallies or 4 in arcade and super special stages. A restart keeps the best lap so far. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
extern u8 D_8005B8CC[];
extern s32 D_800D71D8;
extern s32 D_800D71DC;
extern s8 D_800E146C[];
extern s8 D_800E1470[];
extern s8 D_800E149C[];
extern u8 D_800E14A0[];
extern s8 D_800E14AC[];
extern s8 D_800E14B0[];
extern s8 D_800E14C0;
extern s8 D_800E14CC[];
extern s8 D_800E14D0[];
u8 race_get_game_mode(void);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
void hud_setup_stage_map(void);
void hud_reset_split_times(void);
int sprintf();

void hud_reset_race_info(u8 arg0) {
    s32 i;

    if (race_is_super_special_stage() || race_is_arcade()) {
        D_800D71D8 = 24000;
    } else {
        D_800D71D8 = 48000;
    }
    hud_reset_split_times();
    D_800E14C0 = 0;
    for (i = 0; i < 2; i++) {
        D_800E14B0[i] = 0;
        D_800E14D0[i] = 0;
        D_800E1470[i] = 0;
        D_800E14CC[i] = 0;
        D_800E146C[i] = 0;
        D_800E149C[i] = 0;
        D_800E14AC[i] = 0;
    }
    if (!arg0) {
        D_800D71DC = 0;
        sprintf(D_800E14A0, D_8005B8CC);
    }
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7 || race_get_game_mode() == 4 || race_is_super_special_stage()) {
        hud_setup_stage_map();
    }
}
