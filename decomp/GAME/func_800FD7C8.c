/* ai_get_head_to_head_rival - Gives the driver chosen as the opponent for a given turn of a two-car stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    s8 unk0;
    s8 unk1;
} Pair;

extern Pair race_hold_head_to_head_pairs[]; /* a data table the splitter named func_ */

s8 ai_get_head_to_head_rival(s32 arg0) {
    return race_hold_head_to_head_pairs[arg0].unk1;
}
