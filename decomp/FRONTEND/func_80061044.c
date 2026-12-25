/* race_set_taking_turns - Stores whether the players drive one after the other instead of together on a split screen. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x14]; u32 lo : 17; u32 flag17 : 1; u32 hi : 14; } Config;
extern Config D_8004C64C;

void race_set_taking_turns(s32 arg0) {
    D_8004C64C.flag17 = arg0;
}
