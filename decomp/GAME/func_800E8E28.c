/* race_get_laps_led - Tells how many laps a driver has finished in the lead, for the two-driver race won by leading a set number of laps. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[4]; s8 slot[8]; } Tab;
extern Tab D_800E9C28;

s8 race_get_laps_led(s32 arg0) {
    return D_800E9C28.slot[arg0];
}
