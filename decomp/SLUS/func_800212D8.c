/* race_get_rival_driver_name - Gives the name of a computer-controlled driver, with a separate list for arcade races. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 v[5]; } E20;
typedef struct { u32 a : 2; u32 b : 2; u32 c : 28; } B;
extern E20 D_800497E8[];
extern u32 D_800504C4;
#define X ((D_800504C4 >> 2) & 3)
u8 race_get_game_mode(void);
s32 race_pick_arcade_driver_name(s32);

E20 *race_get_rival_driver_name(u32 arg0) {
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7) {
        return &D_800497E8[race_pick_arcade_driver_name(arg0 - X)];
    }
    if (arg0 >= 0x10) {
        arg0 = 0;
    }
    return &D_800497E8[arg0];
}

