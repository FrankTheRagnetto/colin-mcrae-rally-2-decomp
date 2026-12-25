/* race_set_player_car - Sets the car a player drives and remembers it in the player's profile as their last car. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 vol:6; u32 a:12; u32 idx:4; u32 b:10; u8 pad[0x2C]; } Slot;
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

typedef struct { s32 unk0; s32 unk4; s32 vol; u32 f0:1; u32 f1:1; u32 f2:30; u8 pad10[0xB4]; } Chan;
extern Chan D_8004DA28[];
u8 race_get_game_mode(void);

void race_set_player_car(u8 arg0, u8 arg1) {
    if (race_get_game_mode() == 4) {
        Chan *q = D_8004DA28;
        Chan *c = q + arg0;
        c->vol = arg1;
        c->f1 = 1;
    } else {
        Slot *q = D_8004E050;
        Slot *p = q + arg0;
        s32 idx = p->idx;
        if (idx != 0xF) {
            s32 v = arg1;
            p->vol = v;
            D_8004E354[idx].h0 = v;
            D_8004E350[idx] = 1;
        }
    }

}
