/* save_set_player_race_display - Stores what a player wants to see over the race: times, clock, speedometer, progress and co-driver signs. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad4[0x2C]; } Entry;
typedef struct { u8 p0[0xD]; u8 xD; u8 pE[0xB6]; } Name;
typedef struct { u8 p0[0x584]; u8 x584; u8 p585[0xC7]; } Slot;
extern Name D_8004DA28[];
extern Entry D_8004E050[];
extern Slot D_8004E354[];
s32 race_get_game_mode(void);

void save_set_player_race_display(u8 arg0, u8 *arg1) {
    s32 i;
    if ((u8)race_get_game_mode() == 4) {
        D_8004DA28[arg0].xD = *arg1;
        return;
    }
    i = D_8004E050[arg0].slot;
    if (i != 0xF) {
        D_8004E354[i].x584 = *arg1;
    }
}
