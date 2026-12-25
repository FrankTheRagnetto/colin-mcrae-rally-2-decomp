/* save_store_player_custom_camera - Saves the chase camera a player has just adjusted: its height, distance, tilt and follow speed, always centred behind the car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; s16 f; s32 id; } Snd;
typedef struct { u8 p0[0xC]; s32 fC; u8 p1[0xA0]; Snd s; } A;
typedef struct { u32 b0 : 18; u32 ch : 4; u32 b22 : 10; u8 p[0x2C]; } B;
typedef struct { u8 p0[0x630]; Snd s; u8 p1[8]; } C;
extern A D_8004DA28[];
extern B D_8004E050[];
extern C D_8004E354[];
u8 race_get_game_mode(void);
void save_mark_profile_changed(s32);

void save_store_player_custom_camera(s32 *arg0, s16 arg1, s32 arg2, u8 arg3) {
    Snd s;
    s32 n;

    s.f = arg1;
    s.x = 0;
    s.y = arg0[1];
    s.z = arg0[2];
    s.id = arg2;
    if (race_get_game_mode() == 4) {
        D_8004DA28[arg3].s = s;
        D_8004DA28[arg3].fC |= 2;
    } else {
        n = D_8004E050[arg3].ch;
        if (n != 0xF) {
            D_8004E354[n].s = s;
            save_mark_profile_changed(arg3);
        }
    }
}
