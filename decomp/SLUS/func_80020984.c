/* race_update_type_flags - Works out a set of yes/no facts about the race from the game mode and the stage: rally, arcade, time trial, special stage, rivals on the road, head to head. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct {
    u8 p[0x66C];
    u32 a0 : 25, stage : 5, a30 : 2;
    u32 b0 : 9, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, b14 : 1, b15 : 1, b16 : 1, b17 : 1, b18 : 1, b19 : 13;
} S;
extern S D_8004FE54;
u8 race_get_game_mode(void);

void race_update_type_flags(void) {
    D_8004FE54.b13 = 0;
    if (D_8004FE54.stage == 10) {
        D_8004FE54.b13 = 1;
    }
    D_8004FE54.b16 = 0;
    if (race_get_game_mode() == 7 || race_get_game_mode() == 3) {
        D_8004FE54.b16 = 1;
    }
    D_8004FE54.b15 = 0;
    if (D_8004FE54.b13 && !D_8004FE54.b16) {
        D_8004FE54.b15 = 1;
    }
    D_8004FE54.b12 = 0;
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7) {
        D_8004FE54.b12 = 1;
    }
    D_8004FE54.b14 = 0;
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6) {
        D_8004FE54.b14 = 1;
    }
    D_8004FE54.b10 = 0;
    if (D_8004FE54.b14 || D_8004FE54.b15) {
        D_8004FE54.b10 = 1;
    }
    D_8004FE54.b17 = 0;
    if (race_get_game_mode() == 0 || race_get_game_mode() == 1 || race_get_game_mode() == 2) {
        D_8004FE54.b17 = 1;
    }
    if (!D_8004FE54.b12) {
        D_8004FE54.b18 = 1;
    }
    D_8004FE54.b9 = 0;
    if (D_8004FE54.b17 || race_get_game_mode() == 4) {
        D_8004FE54.b9 = 1;
    }
    D_8004FE54.b11 = 0;
    if (D_8004FE54.b12 || D_8004FE54.b16 || D_8004FE54.b17) {
        D_8004FE54.b11 = 1;
    }
}
