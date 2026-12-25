/* save_note_new_records - After a stage or race, adds the records just broken to a running list, one mark per stage, arcade race or rally, for each player and for the overall record table. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u8 a, b; u16 f2, m, n, f8; } Slot;
typedef struct { s32 n, f4, f8, fC, f10, f14; } Sel;
extern Sel D_80050584;
extern Slot D_80050604[];
extern Slot D_80050634;
u8 race_get_difficulty(void);
u8 track_get_rally(void);
u8 track_get_stage(void);
u8 race_get_arcade_race(void);
u8 race_is_arcade(void);
u8 race_uses_rally_stages(void);
u8 race_get_last_stage(u8, u8);
u8 func_800E8E80(s32);
u8 func_800E8E98(void);

void save_note_new_records(void) {
    s32 i;

    if (race_uses_rally_stages()) {
        for (i = 0; i < D_80050584.n; i++) {
            D_80050604[i].m |= D_80050604[i].a << track_get_stage();
        }
        D_80050634.m |= D_80050634.a << track_get_stage();
    }
    if (race_is_arcade()) {
        for (i = 0; i < D_80050584.n; i++) {
            D_80050604[i].m |= func_800E8E80(i) << race_get_arcade_race();
        }
        D_80050634.m |= func_800E8E98() << race_get_arcade_race();
    }
    if (track_get_stage() == race_get_last_stage(track_get_rally(), race_get_difficulty())) {
        for (i = 0; i < D_80050584.n; i++) {
            D_80050604[i].n |= D_80050604[i].b << track_get_stage();
        }
        D_80050634.n |= D_80050634.b << track_get_stage();
    }
}
