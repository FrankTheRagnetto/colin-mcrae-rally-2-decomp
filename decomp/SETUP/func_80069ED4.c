/* menu_draw_service_stage_page - Draws the first service page: the list of coming stages, a picture that opens up, and the map and weather for the chosen stage. (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 *text; s32 flags; s16 id; u8 padA; u8 val; u8 padC[8]; } Item;
typedef struct { u8 pad0[0x10]; Item items[1]; } Menu;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[0x1C]; Rect rect; } Img;
typedef struct { u8 pad0[4]; s16 w; s16 h; } Screen;
extern Screen *D_80049A00;
extern u8 D_80075DC8[];
extern s32 D_80077B80;
extern Img *D_80077BBC;
extern Rect D_8007C11C;
s16 race_count_stages_until_service(void);
Menu *menu_service_get_main(void);
s32 menu_find_line_index(Menu *, s32);
void menu_draw_service_list(s32, s32, s32, s16, s32, s32);

void menu_draw_service_stage_page(void) {
    Rect r;

    menu_draw_service_list(race_count_stages_until_service(), menu_service_get_main()->items[menu_find_line_index(menu_service_get_main(), 0)].val, 0, D_80077B80, 0x124, 0);
    if (D_80077BBC != 0) {
        D_8007C11C.x = D_80077B80 * D_80049A00->w / 640;
        D_8007C11C.y = D_80049A00->h * 0x6F / 480 - 0xA;
        D_8007C11C.w = D_80049A00->w * 0xA1 / 640;
        D_8007C11C.h = D_80049A00->h * 0x37 / 480;
        r = D_80077BBC->rect;
        r.w = 0xA1;
        r.h = 0x37;
        menu_shape_picture_opening(2, &D_8007C11C);
        gfx_draw_picture_part(D_80077BBC, &r, &D_8007C11C, D_80075DC8, 0, 0);
    }
    menu_update_stage_map(menu_service_get_main()->items[menu_find_line_index(menu_service_get_main(), 0)].val);
    menu_draw_stage_map_panel();
}
