/* race_get_player_driver_name - Gives the name of the player in a given starting place, or nothing if no player profile is attached. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad[0x2C]; } E;
typedef struct { u8 b[0x64C]; } Slot;
typedef struct { u8 b[0xC4]; } G;
extern E D_8004E050[];
extern G D_8004DA28[];
extern Slot D_8004E364[];
u8 race_get_game_mode();

void *race_get_player_driver_name(s32 arg0) {
    s32 s;

    if (race_get_game_mode() == 4) {
        return &D_8004DA28[(u8)arg0];
    }
    s = D_8004E050[(u8)arg0].slot;
    if (s != 0xF) {
        return &D_8004E364[s];
    }
    return 0;
}
