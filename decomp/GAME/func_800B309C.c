/* menu_draw_race_end_menu - Draws the page of the after-race menu that is open now. For the first two pictures after a page change it draws only the dark background, then the page itself, plus the final caption in the championship finale. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 *D_800D718C;
extern s32 *D_800D71D0;
extern s32 D_800D71D4;
extern s32 D_800DED64;
extern s32 D_800E11D4;
void menu_draw_dark_background(void);

void menu_draw_race_end_menu(void) {
    if (D_800D71D0 != D_800D718C && D_800D718C != &D_800DED64) {
        D_800D71D0 = D_800D718C;
        D_800D71D4 = 2;
    }
    if (D_800D71D4 > 0) {
        menu_draw_dark_background();
        D_800D71D4--;
    } else {
        menu_draw_page(D_800D718C);
        if (race_is_championship_finale() & 0xFF) {
            menu_draw_championship_places();
        }
    }
    D_800E11D4 = 0;
}
