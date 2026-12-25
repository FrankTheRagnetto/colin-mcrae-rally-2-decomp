/* save_count_profile_use - When a race is about to start, adds one to a use counter in each player's profile (up to 255); the least used profile is the first to be replaced when room is needed. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 18; u32 id : 4; u32 hi : 10; u32 pad[11]; } B;
typedef struct { u8 pad[0x50]; u32 lo : 7; u32 count : 8; u32 hi : 17; u8 pad54[0x5F8]; } C;
extern B D_8004E050[];
extern C D_8004E354[];
s32 race_get_player_count(void);

void save_count_profile_use(void) {
    s32 i;
    C *c;

    for (i = 0; i < (race_get_player_count() & 0xFF); i++) {
        c = &D_8004E354[D_8004E050[i].id];
        if (c->count < 0xFF) {
            c->count++;
        }
    }
}
