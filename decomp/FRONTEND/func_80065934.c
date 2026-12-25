/* race_set_duel_rule - Stores the winning rule for a two-driver race: a number of laps, opening a time gap, or leading for a number of laps. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x674]; u32 mode : 3; } Game;
extern Game D_8004FE54;

void race_set_duel_rule(s32 arg0) {
    Game *p = &D_8004FE54;
    p->mode = arg0;
}
