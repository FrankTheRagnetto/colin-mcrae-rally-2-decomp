/* save_get_player_records - Finds the personal record book inside a player's profile; nothing if the player has no profile. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:18; u32 idx:4; u32 b:10; s32 pad[11]; } E;
typedef struct { s32 v[403]; } Big;
extern E D_8004E050[];
extern Big D_8004E3D4[];
Big *save_get_player_records(s32 arg0) {
    s32 t;
    if ((t = D_8004E050[arg0].idx) != 0xF) {
        return &D_8004E3D4[D_8004E050[arg0].idx];
    }
    return 0;
}
