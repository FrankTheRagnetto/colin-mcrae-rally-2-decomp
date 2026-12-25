/* menu_reset_calibration - Starts the controller calibration page from scratch: first step, all measured values at zero, and remembers which controller is being calibrated. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80090948;
extern s32 D_8009094C;
extern s32 D_80090978;
extern s8 D_8009097C;
extern s32 D_8009A39C[];
extern s32 D_8009A3AC[];
extern s32 D_8009A3BC[];

void menu_reset_calibration(void) {
    s32 var_a2;

    for (var_a2 = 0; var_a2 < 4; var_a2++) { D_8009A39C[var_a2] = 0; D_8009A3AC[var_a2] = 0; D_8009A3BC[var_a2] = 0; }
    D_80090948 = 0;
    D_8009094C = menu_get_selected_controller();
    D_8009097C = 0;
    D_80090978 = 0;
}
