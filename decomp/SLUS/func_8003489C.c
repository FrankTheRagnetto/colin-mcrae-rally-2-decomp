/* sys_init_hardware - Wakes the console up at power-on: disc drive, graphics, a cleared 320 by 240 picture, 3D maths, pads and sound, in that order, before the game's main loop starts. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK CdInit_v4();                                /* extern */
M2C_UNK ChangeClearPAD(M2C_UNK);                    /* extern */
M2C_UNK PutDispEnv_v5(M2C_UNK *);                   /* extern */
M2C_UNK ResetGraph_v5(M2C_UNK);                     /* extern */
M2C_UNK SetDispMask_v3(M2C_UNK);                    /* extern */
M2C_UNK VSync_v3(M2C_UNK);                          /* extern */
extern M2C_UNK D_800585C0;

void sys_init_hardware(void) {
    ResetCallback();
    CdInit_v4();
    CdReadCallback(0);
    CdSyncCallback(0);
    SetVideoMode(0);
    ResetGraph_v5(0);
    gfx_clear_video_memory(0);
    VSync_v3(0);
    SetDefDispEnv(&D_800585C0, 0, 0, 0x140, 0xF0);
    PutDispEnv_v5(&D_800585C0);
    SetDispMask_v3(1);
    VSync_v3(0);
    InitGeom();
    gfx_set_screen_position(0xC, 4);
    save_init_card_library();
    ChangeClearPAD(0);
    pad_init_all();
    snd_start_up();
    sys_wipe_memory();
}
