/* sys_run_boot_state_machine - The start-up program's main entry, called over and over: the first time it sets up the list of start-up stages, then it runs the current stage each turn. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8005CE7C;
extern M2C_UNK D_8005CE9C;
extern u8 D_8005CEB0;
extern M2C_UNK D_8006E0A0;
extern M2C_UNK D_8006E0B0;

s32 sys_run_boot_state_machine(void) {
    if (D_8005CEB0 != 0) {
        sys_run_stage_updates(&D_8006E0A0);
        sys_run_stage_drawing(&D_8006E0A0);
        sys_advance_stages(&D_8006E0A0);
    } else {
        sys_init_stage_entry(&D_8006E0B0, 0, 0xFF);
        sys_init_stage_machine(&D_8006E0A0, 1, &D_8006E0B0, &D_8005CE7C, &D_8005CE9C);
        D_8005CEB0 = 1;
    }
    return 0;
}
