/* trk_get_route_point_position - Gives the ground position of one point of the stage's route, with the height left at zero. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V;
extern V *D_800E2BA4;
void trk_get_route_point_position(s32 arg0, V *arg1) {
    arg1->x = D_800E2BA4[arg0].x; arg1->y = 0; arg1->z = D_800E2BA4[arg0].y;
}
