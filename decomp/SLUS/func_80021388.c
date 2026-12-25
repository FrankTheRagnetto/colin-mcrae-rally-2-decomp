/* race_get_rival_short_name - Gives the very short name of a computer driver, taking it from a different part of the list for each difficulty in arcade races. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_80049914[];
u8 race_get_game_mode(void);
s32 race_pick_arcade_driver_name(s32);

s32 *race_get_rival_short_name(u32 arg0) {
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7) {
        if (arg0 >= 6) {
            arg0 = 0;
        }
        return &D_80049914[race_pick_arcade_driver_name(arg0)];
    }
    if (arg0 >= 0x10) {
        arg0 = 0;
    }
    return &D_80049914[arg0];
}

