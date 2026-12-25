/* cam_get_heading - Works out the compass direction a player's camera is looking in. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u8 pad[0x54]; } Car;
extern Car D_800DACEC[];
void math_get_matrix_z_axis(VECTOR *, Car *);

void cam_get_heading(s16 *arg0, u8 arg1) {
    VECTOR p;
    s16 a;

    math_get_matrix_z_axis(&p, &D_800DACEC[arg1]);
    a = func_80047868(__builtin_abs(p.vx) >> 4, p.vz >= 0 ? p.vz >> 4 : -p.vz >> 4);
    *arg0 = a;
    if (p.vz < 0) {
        *arg0 = 0x800 - a;
    }
    if (p.vx < 0) {
        *arg0 = -*arg0;
    }
}
