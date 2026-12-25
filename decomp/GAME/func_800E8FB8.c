/* race_retire_car_after_collision - In a two-car special stage, takes a car out of the race and gives it a finish time three minutes later than the current clock. Used on the car lying behind when the two collide. (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 time; s32 unk4; s32 due[6]; u8 pad20[2]; s8 on[6]; } Timer;
typedef struct { u8 pad0[0x306]; u8 count; } Info;
extern s32 D_800DA38C[][9];
extern Timer D_800DA3DC;
extern Info race_order_data;
s32 race_get_final_split_number(void);

void race_retire_car_after_collision(s32 arg0) {
    D_800DA3DC.on[arg0] = 1;
    D_800DA38C[arg0][race_get_final_split_number()] = D_800DA3DC.time;
    D_800DA3DC.due[arg0] = D_800DA3DC.time + 0x4650;
    race_order_data.count++;
}
