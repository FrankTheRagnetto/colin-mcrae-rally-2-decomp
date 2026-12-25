/* cam_get_player_view - Tells which kind of camera view a player prefers, as remembered in their profile or in the knockout player list. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 f0; s32 f4; s32 f8; u32 b0 : 1; u32 b1 : 1; u32 rest : 30; u8 pad2[0xB4]; } A;
typedef struct { u32 lo : 18; u32 slot : 4; u32 hi : 10; u8 pad[0x2C]; } P;
typedef struct { u8 pad[0x50]; u32 lo : 5; u32 b5 : 1; u32 hi : 26; s32 f54; u8 pad2[0x5F4]; } S;
extern A D_8004DA28[];
extern P D_8004E050[];
extern S D_8004E354[];
u8 race_get_game_mode(void);

s32 cam_get_player_view(u8 arg0) {
    u32 slot; s32 r;
    if (race_get_game_mode() == 4) {
        return D_8004DA28[arg0].f4;
    }  {
    slot = D_8004E050[arg0].slot;
    if (slot != 0xF) return D_8004E354[slot].f54; return 0;
    }
    
}

