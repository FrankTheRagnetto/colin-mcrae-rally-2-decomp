/* ai_pick_recovery_move - Decides if a rival is off the road, too close to the edge or facing the wrong way, and picks the rescue: steer either way with throttle or brake, or none. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 p[8]; s8 f8, f9, fA, fB, fC, fD, fE, fF; } Seg;
typedef struct { u8 p0[0x34]; s32 side, turn; u8 p1[0x18]; s32 seg; s32 f58, bend; } Bot;
extern Seg *D_800E71EC;

s32 ai_pick_recovery_move(Bot *o) {
    s32 dir, x, n, near, far, d;

    dir = 0;
    if (o->bend < -0xA0000) {
        dir = 1;
    }
    if (o->bend > 0xA0000) {
        dir = 2;
    }
    x = o->side;
    n = o->seg;
    if (x < 0) {
        near = (D_800E71EC[n].fD << 16) + x;
        far = (D_800E71EC[n].fE << 16) + x;
        d = 0;
        if (far < 0x40000 && D_800E71EC[n].fE <= 0x10) {
            d = far;
        }
        if (near > 0 && near < 0x40000) {
            d = near;
        }
        if (d > 0) {
            if (o->turn > 0x5A0000) {
                return 1;
            }
            if (o->turn - math_mul_fixed(0xF0000, -d) + 0x3C0000 < 0) {
                return 2;
            }
        }
        if (near < 0) {
            if (o->turn > 0) {
                if (o->turn > 0x6E0000) {
                    return 1;
                }
                if (o->turn < 0x460000) {
                    return 3;
                }
                return 5;
            } else {
                if (o->turn < -0x6E0000) {
                    return 2;
                }
                if (o->turn > -0x460000) {
                    return 4;
                }
                return 6;
            }
        }
        d = (D_800E71EC[n].fC << 16) + o->side;
        if (d < 0 && dir != 2) {
            if (o->turn > 0x3C0000) {
                return 1;
            }
            if (o->turn < -0x2D0000) {
                return 2;
            }
            if (o->turn - math_mul_fixed(0x50000, -d) < 0) {
                return 3;
            }
        }
    } else {
        near = (D_800E71EC[n].f9 << 16) - x;
        far = (D_800E71EC[n].fA << 16) - x;
        d = 0;
        if (far < 0x40000 && D_800E71EC[n].fA <= 0x10) {
            d = far;
        }
        if (near > 0 && near < 0x40000) {
            d = near;
        }
        if (d > 0) {
            if (o->turn < -0x5A0000) {
                return 3;
            }
            if (o->turn - math_mul_fixed(0xF0000, d) - 0x3C0000 > 0) {
                return 4;
            }
        }
        if (near < 0) {
            if (o->turn > 0) {
                if (o->turn > 0x6E0000) {
                    return 4;
                }
                if (o->turn < 0x460000) {
                    return 2;
                }
                return 6;
            } else {
                if (o->turn < -0x6E0000) {
                    return 3;
                }
                if (o->turn > -0x460000) {
                    return 1;
                }
                return 5;
            }
        }
        d = (D_800E71EC[n].f8 << 16) - o->side;
        if (d < 0 && dir != 1) {
            if (o->turn > 0x2D0000) {
                return 4;
            }
            if (o->turn < -0x3C0000) {
                return 3;
            }
            if (o->turn - math_mul_fixed(0x50000, d) > 0) {
                return 1;
            }
        }
    }
    if (o->turn > 0x780000) {
        return 4;
    }
    if (o->turn < -0x780000) {
        return 2;
    }
    return 0;
}
