/* save_get_player_custom_camera - Finds a player's saved adjustable chase camera, or nothing if they have no profile. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0xC4]; } A;
typedef struct { u32 lo : 18; u32 id : 4; u32 hi : 10; u32 pad[11]; } B;
typedef struct { u8 pad[0x64C]; } C;
u8 race_get_game_mode();
extern A D_8004DAD8[];
extern B D_8004E050[];
extern C D_8004E984[];
void *save_get_player_custom_camera(u8 arg0) {
    void *r;
    s32 id;
    if (race_get_game_mode() == 4) {
        r = D_8004DAD8 + arg0;
        return r;
    }
        id = D_8004E050[arg0].id;
        if (id == 0xF) r = 0;
        else r = &D_8004E984[id];
    return r;
}
