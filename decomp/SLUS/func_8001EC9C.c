/* save_mark_profile_changed - Flags a player's profile as changed, done each time a record, a setting or a running tally in it is updated. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u32 pad0[3]; u32 b0 : 1; u32 b1 : 1; u32 bRest : 30; u32 pad10[45]; } A;
typedef struct { u32 b0 : 18; u32 b18 : 4; u32 b22 : 10; u32 pad4[11]; } B;
extern A D_8004DA28[];
extern B D_8004E050[];
extern u8 D_8004E350[];
u8 race_get_game_mode(void);

void save_mark_profile_changed(s32 arg0) {
    s32 t;

    if (race_get_game_mode() == 4) {
        D_8004DA28[arg0].b1 = 1;
    } else {
        t = D_8004E050[arg0].b18;
        if (t != 0xF) {
            D_8004E350[t] = 1;
        }
    }
}
