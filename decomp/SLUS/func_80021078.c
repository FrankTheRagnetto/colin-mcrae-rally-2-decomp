/* race_advance_arcade_championship - Moves the arcade championship to its next race and says whether there is one to drive; the third group has no next race here. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 pad0[0x66C]; u32 b0 : 30; u32 b30 : 2; u32 c0 : 2; u32 c2 : 30; } Opt;
extern Opt D_8004FE54;
u8 race_get_game_mode(void);

s32 race_advance_arcade_championship(void) {
    if (race_get_game_mode() != 5) {
        return 0;
    }
    D_8004FE54.c0++;
    if (D_8004FE54.c0 < 3 && D_8004FE54.b30 != 2) {
        return 1;
    }
    return 0;
}
