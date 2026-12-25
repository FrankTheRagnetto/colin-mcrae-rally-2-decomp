/* trk_get_route_point - Gives the record of one point of the stage's route: its place on the ground, its flags and its co-driver note. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 a, b, c; } E;
extern E *D_800E2BA4;
extern s32 D_800E2BAC;

E *trk_get_route_point(s32 arg0) {
    if (D_800E2BAC == 0) {
        return NULL;
    }
    return &D_800E2BA4[arg0];
}
