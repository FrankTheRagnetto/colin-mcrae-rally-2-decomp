/* cam_load_cockpit_data - Finds, in the car's own data file, the measures of its interior: wiper angles and limits, steering wheel tilt and driver's head position. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[0xABB]; u8 unkABB; } Car;
extern u8 *D_800DA8D8[];
extern u8 *D_800DA8E0[];
extern u8 *D_800DA8E8[];
extern u8 *D_800DA8F0[];
extern u8 *D_800DA8F8[];
extern u8 *D_800DA998[];
extern s8 D_800DA9AC[];
extern u8 *D_800DA9DC[];
extern Car *D_800DE5D0[];
u8 *car_get_data_section(Car *, s32);

void cam_load_cockpit_data(s32 arg0) {
    Car *c;
    u8 *p;

    c = D_800DE5D0[arg0];
    if (c->unkABB >= 7 && c->unkABB <= 9) {
        D_800DA9AC[arg0] = 1;
    } else {
        D_800DA9AC[arg0] = 0;
    }
    p = car_get_data_section(c, 5);
    D_800DA8D8[arg0] = p;
    p += 8;
    D_800DA8E8[arg0] = p;
    p += 4;
    D_800DA998[arg0] = p;
    p += 0xC;
    D_800DA8F8[arg0] = p;
    p += 4;
    D_800DA9DC[arg0] = p;
    p += 8;
    D_800DA8E0[arg0] = p;
    p += 8;
    D_800DA8F0[arg0] = p;
}
