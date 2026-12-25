/* menu_toggle_repair - When the player confirms a line of the repair list, repairs that part, or undoes the repair if it was already done. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80077C80;

void menu_toggle_repair(s32 arg0, void *arg1) {
    if (menu_is_part_repaired(menu_get_service_player(), *((__typeof__(D_80077C80) *)((char *)&D_80077C80 + (M2C_FIELD(arg1, u8 *, 0xB) * 4)))) & 0xFF) {
        menu_service_undo_repair(arg0, arg1);
        return;
    }
    car_repair_selected_part(arg0, arg1);
}
