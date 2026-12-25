/* car_get_tyre_dirt_record - Finds the record of dust and splashes on a player's four tyres; gives nothing if the player has no profile. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u32 a:18; u32 b:4; u32 c:10; u8 pad[0x2C]; } A;
typedef struct { u8 pad[0x64C]; } B;
typedef struct { u8 pad[0xC4]; } C;
extern C D_8004DA38[];
extern A D_8004E050[];
extern B D_8004E8DC[];
s32 race_get_game_mode(void);

void *car_get_tyre_dirt_record(u8 arg0) {
    s32 n;

    if ((race_get_game_mode() & 0xFF) == 4) {
        return &D_8004DA38[arg0];
    }
    n = D_8004E050[arg0].b;
    if (n != 0xF) {
        return &D_8004E8DC[n];
    }
    return NULL;
}
