/* race_is_championship_finale - Tells whether the game is on the extra scene after the last rally of a championship. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u32 b0 : 20; u32 b20 : 5; u32 b25 : 5; u32 b30 : 2; } Stage;
extern Stage D_800504C0;
u8 race_get_game_mode(void);
s32 race_get_difficulty(void);

s32 race_is_championship_finale(void) {
    u8 mode;
    u8 b;
    s32 c;
    s32 x;

    mode = race_get_game_mode();
    x = race_get_difficulty();
    b = x;
    c = D_800504C0.b20;
    if (b != 0) {
        x = 1;
    }
    if (c == x || b != 0) {
        c = 0;
    }
    return mode == 0 && D_800504C0.b20 == 8 && D_800504C0.b25 == 11;
}
