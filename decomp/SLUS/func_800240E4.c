/* race_get_championship_wins - Tells how many rallies a competitor has won in the championship. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32;
extern s8 D_80050640[];

s8 race_get_championship_wins(s32 arg0) {
    s8 *p = &D_80050640[arg0];
    return *(s8 *)(p + 0x70);
}
