/* race_get_split_time_count - Tells how many competitors already have a time at a given timing point. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0x1F4]; s8 slot[8]; } Tab;
extern Tab D_800E26EC;

s8 race_get_split_time_count(s32 arg0) {
    return D_800E26EC.slot[arg0];
}
