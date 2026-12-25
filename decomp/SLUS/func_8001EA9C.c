/* race_get_player_gearbox - Tells whether a player drives with automatic gears (1) or manual gears (0); a player with no profile counts as automatic. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u32 pad0[3]; u8 b0 : 1; u8 b1 : 7; u8 padD[3]; u32 pad10[45]; } A;
typedef struct { u32 b0 : 18; u32 b18 : 4; u32 b22 : 10; u32 pad4[11]; } B;
typedef struct { u8 pad0[0x50]; u32 b0 : 5; u32 b5 : 1; u32 b6 : 26; u8 pad54[0x5F8]; } C;
extern A D_8004DA28[];
extern B D_8004E050[];
extern C D_8004E354[];
u8 race_get_game_mode(void);

s32 race_get_player_gearbox(u8 arg0) {
    s32 t;
    s32 r;

    if (race_get_game_mode() == 4) {
        return D_8004DA28[arg0].b0;
    }
    t = D_8004E050[arg0].b18;
    if (t == 0xF) {
        r = 1;
    } else {
        r = D_8004E354[t].b5;
    }
    return r;
}
