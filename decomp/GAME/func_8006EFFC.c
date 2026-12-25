/* race_reset_timing - Wipes split times, lap times, finish marks and running order before a race, and puts the cars in their starting order. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s8 order[6]; s8 x6[12][9]; s8 x72[12][9][6]; u8 pad2FA[0xC]; s8 x306; } Race;
typedef struct { s32 x0; s32 x4[9]; u8 pad28[0x54]; s32 x7C; s8 x80, pos, x82, x83; s32 x84; } Row;
typedef struct { s8 x0[4]; s8 x4[2]; s8 x6, x7; } Tab;
typedef struct { s8 x0[2]; s8 x2; } Pair;
typedef struct { u8 pad0[0x20]; s8 x20, x21; s8 x22[6]; } Timer;
extern s32 D_800DA38C[][9];
extern Timer D_800DA3DC;
extern s32 D_800DA3E0;
extern Race race_order_data; /* data, named func_ by the splitter */
extern Row D_800E9358[];
extern s32 D_800E9688[][12][5];
extern Tab D_800E9C28;
extern Pair D_800E9C34;
u8 race_get_game_mode(void);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_is_time_trial(void);
u8 race_is_duel_rule_on(void);
s32 race_get_arcade_grid_place(s32);
s32 race_get_tracked_car_count(void);


void race_reset_timing(void) {
    s32 n, i, j, p, last;

    n = race_get_tracked_car_count();
    D_800DA3E0 = 0;
    if (race_is_arcade() || race_is_super_special_stage()) {
        race_order_data.x306 = 0;
        for (i = 0; i < 12; i++) {
            for (j = 0; j < 9; j++) race_order_data.x6[i][j] = 0;
        }
        for (i = 0; i < 2; i++) {
            D_800E9C34.x0[i] = 0;
            D_800E9C34.x2 = 0;
            for (j = 0; j < 9; j++) D_800DA38C[i][j] = 0;
        }
        for (p = 0; p < n; p++) {
            for (i = 0; i < 12; i++) {
                for (j = 0; j < 9; j++) race_order_data.x72[i][j][p] = -1;
            }
        }
        for (p = 0; p < n; p++) {
            last = n - 1;
            D_800E9358[p].pos = last - p;
            if (race_get_game_mode() == 5 && n >= 3) D_800E9358[p].pos = last - race_get_arcade_grid_place(p);
            race_order_data.order[D_800E9358[p].pos] = p;
            D_800E9358[p].x82 = -1;
            D_800E9358[p].x0 = 0;
            D_800E9358[p].x7C = 0;
            if (race_is_arcade()) {
                for (i = 0; i < 12; i++) {
                    for (j = 0; j < 5; j++) D_800E9688[p][i][j] = 0;
                }
            }
            for (j = 0; j < 9; j++) D_800E9358[p].x4[j] = 0;
            D_800E9358[p].x80 = -1;
            D_800E9358[p].x83 = 0;
        }
        if (race_is_duel_rule_on()) {
            for (i = 0; i < 2; i++) D_800E9C28.x4[i] = 0;
            D_800E9C28.x6 = D_800E9C28.x7 = 0;
        }
    }
    for (p = 0; p < n; p++) D_800DA3DC.x22[p] = 0;
    D_800DA3DC.x21 = race_is_arcade() && race_is_time_trial();
    D_800DA3DC.x20 = 0;
}
