/* menu_open_main_menu - Prepares the main menu when it opens: notes the time, resets the sliding row list and measures the width of each word. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 unk0; s16 w, h; } Scr;
typedef struct { u8 pad0[0xC]; s16 text; u8 padE[6]; } Item;
typedef struct { u8 pad0[6]; s8 n; s8 m; Item item[1]; } Menu;
typedef struct { s32 unk0; s32 unk4; s32 n; s32 item[21]; s32 w; s32 unk64; s32 unk68; s32 unk6C; Menu *unk70; } List;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern s32 D_8009AF68;
List *menu_get_main_menu_strip(void);

static inline void setCount(List *p, s32 n) {
    p->unk0 = 0;
    p->n = n;
}

void menu_open_main_menu(Menu *arg0) {
    s32 i;
    List *p;

    D_8009AF68 = sys_get_clock_hundredths();
    menu_init_main_animation();
    p = menu_get_main_menu_strip();
    p->unk0 = 0;
    p->unk4 = 0;
    p->unk64 = arg0->m;
    p->unk68 = arg0->m;
    p->w = D_80049A00->w * 0x18 / 640;
    setCount(p, arg0->n);
    p->unk64 = arg0->m;
    for (i = 0; i < arg0->n; i++) {
        strcpy(D_80054B6C, text_get_string(arg0->item[i].text));
        text_to_lowercase(D_80054B6C);
        p->item[i] = text_measure_width(2, D_80054B6C);
    }
    p->unk6C = menu_get_clock();
    p->unk70 = arg0;
}
