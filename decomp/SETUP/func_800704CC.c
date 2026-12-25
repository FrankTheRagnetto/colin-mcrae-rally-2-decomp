/* menu_service_run_program - Runs the service area program one turn at a time: sets it up on the first call, then updates, draws and changes step. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80077D0C;
extern M2C_UNK D_80077D34;
extern u8 D_80077D54;
extern M2C_UNK D_8007C800;
extern M2C_UNK D_8007C808;

s32 menu_service_run_program(void) {
    if (D_80077D54 != 0) {
        sys_run_stage_updates(&D_8007C808);
        sys_run_stage_drawing(&D_8007C808);
        sys_advance_stages(&D_8007C808);
    } else {
        sys_init_stage_entry(&D_8007C800, 0, 0xFF);
        sys_init_stage_machine(&D_8007C808, 1, &D_8007C800, &D_80077D0C, &D_80077D34);
        D_80077D54 = 1;
    }
    return 0;
}
