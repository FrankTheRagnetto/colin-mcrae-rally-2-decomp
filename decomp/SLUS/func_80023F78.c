/* race_get_arcade_place - Tells which place a driver holds in the arcade championship table, counting from 0. */
typedef signed char s8; typedef int s32;
extern s8 D_80050720[];

s8 race_get_arcade_place(s32 arg0) {
    s8 *p = &D_80050720[arg0];
    return p[0x4A];
}
