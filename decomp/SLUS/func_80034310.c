/* sys_advance_stages - At the end of each turn, moves every entry of a stage machine to its next stage if a change was asked for, otherwise adds one to the count of turns spent in the current stage. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; s32 t; } E;
typedef struct { u32 lo:24; u32 f:2; u32 hi:6; } F;
typedef struct { u8 n; u8 pad[3]; E *e; } T;
extern u8 D_800585A8;
extern E *D_800585AC;

void sys_advance_stages(T *arg0) {
    for (D_800585A8 = 0; D_800585A8 < arg0->n; D_800585A8++) {
        D_800585AC = &arg0->e[D_800585A8];
        if (D_800585AC->b3 & 3) {
            D_800585AC->b0 = D_800585AC->b2;
            D_800585AC->b2 = 0;
            D_800585AC->t = 0;
            ((F *)D_800585AC)->f = 0;
        } else {
            D_800585AC->t++;
        }
    }
}
