/* save_get_player_typed_name - Gives the full name a player typed for their profile, or nothing if they have no profile. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u32 a:18; u32 b:4; u32 c:10; u8 pad[0x2C]; } A;
typedef struct { u8 pad[0x64C]; } B;
extern A D_8004E050[];
extern B D_8004E370[];

B *save_get_player_typed_name(u8 arg0) {
    s32 n = D_8004E050[arg0].b;
    if (n != 0xF) {
        return &D_8004E370[n];
    }
    return NULL;
}
