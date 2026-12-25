/* menu_run_state_machine - The main entry of the menus, called every turn: the first time it sets up the list of menu stages, then it runs the stage that is active. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800499A8;
extern M2C_UNK D_800499C8;
extern u8 D_800499EC;
extern M2C_UNK D_80050788;
extern M2C_UNK D_80050798;

s32 menu_run_state_machine(void) {
    if (D_800499EC != 0) {
        sys_run_stage_updates(&D_80050788);
        sys_run_stage_drawing(&D_80050788);
        sys_advance_stages(&D_80050788);
    } else {
        sys_init_stage_entry(&D_80050798, 0, 0xFF);
        sys_init_stage_machine(&D_80050788, 1, &D_80050798, &D_800499A8, &D_800499C8);
        D_800499EC = 1;
    }
    return 0;
}
