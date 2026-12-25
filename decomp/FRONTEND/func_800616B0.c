/* race_reset_knockout_players - Wipes the eight player entries of the knockout challenge and gives each the default gearbox and camera choices. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[4];
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 6;
    u32 f8 : 2;
    u32 f10 : 1;
    u32 f11 : 1;
    u32 f12 : 1;
    u32 f13 : 2;
    u32 f15 : 1;
    u32 f16 : 16;
    u8 pad10[0xB4];
} Stage;
extern Stage D_8004DA28[];
s32 cam_get_default_view(void);

void race_reset_knockout_players(void) {
    s32 i;

    sys_fill_memory(D_8004DA28, 0, 0x620);
    for (i = 0; i < 8; i++) {
        D_8004DA28[i].f1 = 0;
        D_8004DA28[i].f0 = 1;
        D_8004DA28[i].unk4 = cam_get_default_view();
        save_reset_player_camera(i);
        D_8004DA28[i].f10 = 1;
        D_8004DA28[i].f11 = 1;
        D_8004DA28[i].f12 = 1;
        D_8004DA28[i].f15 = 1;
        D_8004DA28[i].f8 = 0;
    }
}
