/* save_reset_player_profile - Wipes a player's profile and gives it its starting values: automatic gears on, a default date of 1 January 1976, the standard adjustable camera and nothing left to save. */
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

void save_reset_player_profile(s32 arg0) {
    Slot *q = D_8004E050;
    Slot *p = q + arg0;

    sys_fill_memory(&D_8004E354[p->idx], 0, sizeof(Rec));
    D_8004E354[p->idx].unk54 = 4;
    D_8004E354[p->idx].f16 = 1;
    D_8004E354[p->idx].f8 = 1;
    D_8004E354[p->idx].f0 = 0x7E;
    D_8004E354[p->idx].h5 = 1;
    D_8004E354[p->idx].g0 = 0xF11;
    D_8004E354[p->idx].k3 = 1;
    D_8004E354[p->idx].k2 = 1;
    D_8004E354[p->idx].k4 = 1;
    D_8004E354[p->idx].k7 = 1;
    D_8004E354[p->idx].k0 = 0;
    save_reset_player_camera(arg0);
    D_8004E350[p->idx] = 0;
}
