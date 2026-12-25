/* gfx_update_lightning - Runs the thunderstorm: at random intervals starts a short spell in which the sky flickers with lightning, but only when it is raining very hard. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 t0, t1; s16 id; } T;
typedef struct { u8 p0[0x170]; s16 cur, prev; } G;
typedef struct { s32 kind; u8 p4[0x50]; s32 speed; } O;
extern s32 D_800D7288;
extern G D_800E4060;
extern s16 D_800E41D0;
extern O *D_800E422C;
extern T D_800E4230;
extern s16 D_800E4238;
s32 rand(void);

void gfx_update_lightning(void) {
    O *o = D_800E422C;

    if (D_800E4230.t0 != 0) {
        D_800E4230.t0 -= D_800D7288;
        if (D_800E4230.t0 < 0) {
            D_800E4230.id = gfx_pick_random_sky_direction();
            gfx_stub_after_sky_direction();
            D_800E4230.t0 = 0;
        }
    } else {
        D_800E4230.t1 -= D_800D7288;
        if (D_800E4230.t1 < 0) {
            D_800E4230.t0 = math_mul_fixed((rand() & 0x7FFF) * 2, 0x1770000) + 0x7D0000;
            D_800E4230.t1 = math_mul_fixed((rand() & 0x7FFF) * 2, 0x140000) + 0x140000;
            D_800E4230.id = -1;
        }
    }
    D_800E4060.prev = D_800E4060.cur;
    if ((rand() & 0x7FFF) * 2 < 0x4CCC && o->speed > 0xCCCC && o->kind == 1) {
        D_800E4060.cur = D_800E4238;
    } else {
        D_800E41D0 = -1;
    }
}
