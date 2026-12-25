/* cam_get_view_kind - Tells which kind of view a player is using, for example behind the car, on the car, or trackside. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 unk0; s32 unk4; u8 pad[0x4C]; } E;
extern E D_800DAA54[];
extern u8 D_800DACD4[];
extern E D_800DACE4[];

s32 cam_get_view_kind(u8 arg0) {
    if (D_800DACE4[arg0].unk4 == 8) {
        return 8;
    }
    return D_800DAA54[arg0 * 2 + D_800DACD4[arg0]].unk4;
}
