/* menu_service_quit_rally - Leaves the rally from the service area, first adding the records beaten so far to the players' profiles. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_service_quit_rally(void) {
    save_count_new_records();
    sys_request_state_change(menu_service_get_state_machine(), 0, 2, 2);
}
