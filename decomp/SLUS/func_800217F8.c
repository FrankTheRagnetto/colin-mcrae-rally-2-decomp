/* save_reset_new_records - Before a new rally or race, notes the players, game type and difficulty, and clears all the marks saying who has broken a record. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 a, b, c, d; s16 x, y, z; } Rec;
typedef struct { s32 n; s32 unk4; s32 unk8; s32 unkC; s32 unk10; } Cfg;
extern Cfg D_80050584;
extern Rec D_80050604[];
extern Rec D_80050634;
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
u8 race_get_difficulty(void);

static inline void reset(Rec *p) {
    p->z = 0;
    p->x = 0;
    p->y = 0;
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
}

void save_reset_new_records(void) {
    s32 i;

    D_80050584.n = race_get_player_count();
    D_80050584.unk4 = race_get_game_mode();
    D_80050584.unk10 = race_get_difficulty();
    race_refresh_record_selection();
    for (i = 0; i < D_80050584.n; i++) {
        reset(&D_80050604[i]);
    }
    reset(&D_80050634);
}
