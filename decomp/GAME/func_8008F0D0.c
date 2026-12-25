/* snd_restart_codriver_at_car - After a car is put back on the road, makes the co-driver carry on from where the car now is and drops the words still waiting. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 a; s32 b; u32 f0 : 1; u32 f1 : 1; u32 f2 : 30; } Rec;
extern Rec D_800DB2C0[];
extern s32 D_800DB3C0[];
extern s32 D_800DB3C8[];
extern void *D_800DE5D0[];
s32 trk_get_car_route_point(void *);

void snd_restart_codriver_at_car(s32 arg0) {
    s32 i;

    D_800DB3C0[arg0] = trk_get_car_route_point(D_800DE5D0[arg0]);
    D_800DB3C8[arg0] = trk_get_car_route_point(D_800DE5D0[arg0]);
    for (i = 0; i < 5; i++) {
        D_800DB2C0[i].f0 = 0;
        D_800DB2C0[i].f1 = 0;
        D_800DB2C0[i].a = D_800DB2C0[i].b = -1;
    }
}
