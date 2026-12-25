/* save_get_player_race_display - Finds a player's choices of what to show over the race, or nothing if they have no profile. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 b[0x64C]; } B;
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad4[0x2C]; } Entry;
extern u8 D_8004DA35[];
extern Entry D_8004E050[];
extern B D_8004E8D8[];
u8 race_get_game_mode(void);

void *save_get_player_race_display(u8 arg0) {
    void *r;
    s32 i;
    if (race_get_game_mode() == 4) {
        i = arg0;
        r = (void *)((s32)D_8004DA35 - -(i * 0xC4));
    } else {
        i = D_8004E050[arg0].slot;
        if (i == 0xF) {
            return 0;
        }
        r = &D_8004E8D8[i];
    }
    return r;
}
