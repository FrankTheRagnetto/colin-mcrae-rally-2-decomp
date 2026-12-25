/* race_get_arcade_driver_at_place - Tells which driver holds a given place in the arcade championship table. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x44]; s8 slot[8]; } Tab;
extern Tab D_80050720;

s8 race_get_arcade_driver_at_place(s32 arg0) {
    return D_80050720.slot[arg0];
}
