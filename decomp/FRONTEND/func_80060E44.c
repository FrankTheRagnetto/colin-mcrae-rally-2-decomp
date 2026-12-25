/* menu_restore_choices_after_demo - After the self-playing demo, puts back the player's own choices: kind of game, drivers, difficulty, rivals, laps, rally and stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct {
    u8 pad0[0x14];
    u32 b0 : 3; u32 b3 : 7; u32 b10 : 3; u32 b13 : 4; u32 b17 : 6; u32 b23 : 4; u32 b27 : 4; u32 b31 : 1;
} Opt;
extern u8 D_8004C648;
extern Opt D_8004C64C;
extern u8 D_8004D9F4;
extern u8 D_8004D9F8;
extern u8 D_8004D9FC;
extern u8 D_8004DA00;
extern u8 D_8004DA04;
extern u8 D_8004DA08;
extern u8 D_8004DA0C;
extern u8 D_8004DA10;
extern s32 D_8004DA18;
extern s32 D_8004DA1C;
void race_set_rival_count(s32);
void race_set_arcade_level(u8);
void race_set_arcade_race(u8);
void race_set_lap_count(u8);
void trk_set_stage(u8);
void trk_set_rally(u8);

void menu_restore_choices_after_demo(void) {
    s32 t;

    t = D_8004C648;
    D_8004C64C.b3 = t;
    D_8004C64C.b13 = D_8004DA04;
    D_8004C64C.b10 = D_8004D9FC;
    race_set_rival_count(D_8004DA10);
    race_set_arcade_level(D_8004D9F4);
    race_set_arcade_race(D_8004D9F8);
    race_set_lap_count(D_8004DA08);
    trk_set_stage(D_8004DA00);
    trk_set_rally(D_8004DA0C);
    D_8004C64C.b23 = D_8004DA18;
    D_8004C64C.b27 = D_8004DA1C;
}
