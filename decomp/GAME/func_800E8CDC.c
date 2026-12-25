/* race_get_lap_split_time - Gives a checkpoint time from a car's last completed lap, measured from the start of that lap. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 pad[10]; s32 v[24]; } S;
extern S D_800E9358[];
s32 race_get_lap_split_time(s32 arg0, s32 arg1) {
    return D_800E9358[arg0].v[arg1];
}
