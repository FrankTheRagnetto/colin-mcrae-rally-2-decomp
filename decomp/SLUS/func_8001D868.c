/* save_give_car_to_player - Adds a car to those a player owns and says whether it was really new. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:18; u32 idx:4; u32 b:10; u8 pad[0x2C]; } Slot;
typedef struct {
    u8 pad0[0x14];
    u32 f0:8; u32 f8:4; u32 f12:4; u32 f16:5; u32 f21:11;
    u8 pad18[0x34];
    u32 g0:21; u32 g21:11;
    u32 h0:5; u32 h5:1; u32 h6:26;
    s32 unk54;
    u8 pad58[0x52C];
    u32 k0:2; u32 k2:1; u32 k3:1; u32 k4:1; u32 k5:2; u32 k7:1; u32 k8:24;
    u8 pad588[0xC4];
} Rec;
extern Slot D_8004E050[];
extern u8 D_8004E350[];
extern Rec D_8004E354[];

s32 save_give_car_to_player(s32 arg0, s32 arg1) {
    Slot *q = D_8004E050;
    Slot *p = q + arg0;
    s32 bit;

    if (p->idx != 0xF) {
        bit = 1;
        bit <<= arg1;
        if (!(bit & D_8004E354[p->idx].g0)) {
            D_8004E354[p->idx].g0 |= bit;
            D_8004E350[p->idx] = 1;
            save_count_new_car(arg0);
            return 1;
        }
    }
    return 0;
}
