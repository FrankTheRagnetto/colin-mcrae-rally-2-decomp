/* race_set_drivers_per_turn - Lists who drives in each go: everybody at once, or one player per go when players take turns. */
typedef unsigned char u8; typedef signed char s8; typedef int s32; typedef unsigned int u32;
typedef struct { s8 n[8]; s8 list[8][2]; } Grid;
typedef struct { s8 f0[4]; s8 f4[8]; } Src;
extern Grid D_800E2B7C;
extern Src D_800E26EC;
u8 race_get_player_count(void);
u32 race_get_player_setup(void);

void race_set_drivers_per_turn(void) {
    s32 i, cnt, row;

    cnt = race_get_player_count();
    switch (race_get_player_setup()) {
    case 0:
    case 1:
        row = 0;
        D_800E2B7C.n[row] = cnt;
        for (i = 0; i < cnt; i++) {
            D_800E2B7C.list[row][i] = D_800E26EC.f4[i];
        }
        break;
    case 4:
        for (i = 0; i < race_get_player_count(); i++) {
            D_800E2B7C.n[i] = 1;
            D_800E2B7C.list[i][0] = D_800E26EC.f4[i];
        }
        break;
    }
}
