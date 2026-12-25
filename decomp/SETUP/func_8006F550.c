/* menu_service_build_stage_page - Builds a page with no choices that only shows the stage information and map; nothing seen opens it, so it may be a leftover. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_skip_stage_overview_update;
extern M2C_UNK D_8006DD84;
extern M2C_UNK D_8006EF1C;
extern M2C_UNK D_8007C200;
extern M2C_UNK D_8007C5A0;

void menu_service_build_stage_page(void) {
    menu_init_page(&D_8007C5A0, 0, -1, 0, &D_8007C200, 0, 1, 0, 0);
    menu_set_page_hooks(&D_8007C5A0, 0, &menu_skip_stage_overview_update, &D_8006DD84, &D_8006EF1C);
    menu_finish_page(&D_8007C5A0, 0);
    menu_set_allowed_controls(&D_8007C5A0, 0, 0, 0, 1);
}
