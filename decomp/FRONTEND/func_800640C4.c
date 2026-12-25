/* save_set_player_auto_gears - Stores whether a player wants automatic gears, in their profile or in the knockout player list, and marks it as needing to be saved. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 pad[0xC]; u32 b0 : 1; u32 b1 : 1; u32 rest : 30; u8 pad2[0xB4]; } A;
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad[0x2C]; } P;
typedef struct { u8 pad[0x50]; u32 lo : 5; u32 b5 : 1; u32 hi : 26; u8 pad2[0x5F8]; } S;
extern A D_8004DA28[];
extern P D_8004E050[];
extern u8 D_8004E350[];
extern S D_8004E354[];
u8 race_get_game_mode(void);

void save_set_player_auto_gears(u8 arg0, u8 arg1) {
    if (race_get_game_mode() == 4) {
        D_8004DA28[arg0].b0 = arg1;
        D_8004DA28[arg0].b1 = 1;
    } else {
        s32 slot = D_8004E050[arg0].slot;
        if (slot != 0xF) {
            D_8004E354[slot].b5 = arg1;
            D_8004E350[slot] = 1;
        }
    }
}

