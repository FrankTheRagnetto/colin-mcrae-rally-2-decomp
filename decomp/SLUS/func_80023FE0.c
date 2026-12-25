/* race_get_arcade_wins - Tells how many races a driver has won in the arcade championship. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x56]; s8 slot[8]; } Tab;
extern Tab D_80050720;

s8 race_get_arcade_wins(s32 arg0) {
    return D_80050720.slot[arg0];
}
