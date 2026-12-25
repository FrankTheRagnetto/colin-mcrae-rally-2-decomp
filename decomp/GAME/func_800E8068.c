/* ai_load_racing_lines - Sets up the rivals' racing lines after loading, moving each one so that it starts from the track's first route point. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { u8 pad0[0xB90]; s32 x[370]; s32 z[370]; } Ghost;
extern Ghost *D_800E8338[];

Ghost *ai_load_racing_lines(Ghost *arg0, s32 arg1, s32 arg2) {
    V3 v;
    s32 n;
    s32 i;
    s32 j;

    trk_get_route_point_position(0, &v);
    n = trk_get_route_point_count();
    for (i = 1; i <= arg2; i++) {
        D_800E8338[i] = arg0;
        arg0++;
        for (j = 0; j < n; j++) {
            D_800E8338[i]->x[j] += v.x;
            D_800E8338[i]->z[j] += v.z;
        }
    }
    return arg0;
}
