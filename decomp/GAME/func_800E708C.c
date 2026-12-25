/* ai_get_road_edge_distance - Tells how much road a rival has left before the outer edge; the game uses it to skip the scenery collision work for rivals safely on the road. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E71F0;

s32 ai_get_road_edge_distance(s32 arg0) {
    return ((struct { u8 p[372]; s32 a[1]; } *)&D_800E71F0)->a[arg0];
}
