/* menu_draw_service_quit_page - Draws the last page of the service area: a question and its two answers, to leave or stay. (a best reading, not sure) */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern void *D_80049A00;
extern M2C_UNK D_80075D9C;
extern M2C_UNK D_80075DAC;
typedef struct { u8 pad0[0xB]; u8 b; u8 pad[8]; } Ent;
typedef struct { u8 pad0[0x10]; Ent e[1]; } Obj;
Obj *menu_service_get_main(void);

void menu_draw_service_quit_page(void) {
    text_draw_typed(4, 4, 0, text_get_string(0x12F), (s32) (s16) ((M2C_FIELD(D_80049A00, s16 *, 4) * 0xF0) / 640), (s32) (s16) ((M2C_FIELD(D_80049A00, s16 *, 6) * 0xC8) / 480), &D_80075D9C, &D_80075DAC, 0x11);
    menu_draw_service_list(2, menu_service_get_main()->e[menu_find_line_index(menu_service_get_main(), 5)].b, 3, 0xF0, 0xD7, 0);
}
