/* sys_run_main_loop - The heart of the program: starts screen, disc, sound and pads, then forever updates the sounds and runs whichever part of the game is active (start-up, menus, race...), waiting for the screen if nothing was drawn. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK EnableEvent(s32);                           /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
s32 OpenEvent(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);  /* extern */
M2C_UNK SetRCnt_v3(M2C_UNK, M2C_UNK, M2C_UNK);      /* extern */
s32 SetSp(M2C_UNK);                                 /* extern */
M2C_UNK VSync_v3(M2C_UNK);                          /* extern */
extern u8 D_80049ED4;
extern s32 D_80049ED8;
extern s32 D_800585B0;
extern s32 D_800585B4;

void sys_run_main_loop(s32 arg0, s32 arg1) {
    s32 temp_v0;

    sys_do_nothing_at_start();
    sys_init_hardware();
    cd_init_drive();
    sys_init_screen_and_files(arg1);
    EnterCriticalSection();
    temp_v0 = OpenEvent(0xF2000001, 2, 0x2000, 0);
    D_800585B4 = temp_v0;
    EnableEvent(temp_v0);
    SetRCnt_v3(0xF2000001, 0xFFFF, 0x1000);
    ExitCriticalSection();
    D_80049ED8 = SetSp(0x1F800400);
    do {
        D_80049ED4 = 0;
        snd_update_voices();
        D_800585B0 = sys_run_current_program();
        snd_repeat_music();
        if (D_80049ED4 == 0) {
            VSync_v3(0);
        }
    } while (D_800585B0 == 0);
}
