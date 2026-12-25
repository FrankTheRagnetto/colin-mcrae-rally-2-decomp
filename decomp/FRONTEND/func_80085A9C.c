/* menu_open_rally_records_page - Opens the page of best whole-rally times: gets the sliding strip of the eight rally names ready by measuring each name. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[6]; s8 n; s8 unk7; struct { u8 pad[0xC]; s16 id; u8 pad2[6]; } items[1]; } Menu;
typedef struct { s32 unk0; s32 unk4; s32 n; s32 w[21]; s32 unk60; s32 pad64[2]; s32 unk6C; Menu *menu; } Work;
typedef struct { u8 pad0[4]; s16 w; s16 h; } Screen;
extern Screen *D_80049A00;
extern u8 D_80054B6C[];
extern Work D_8009B248;
s32 menu_get_clock(void);

void menu_open_rally_records_page(Menu *arg0) {
    s32 i;
    Work *p = &D_8009B248;

    p->unk6C = menu_get_clock();
    p->menu = arg0;
    p->unk60 = D_80049A00->w * 24 / 640;
    p->n = arg0->n;
    p->unk0 = 0;
    p->unk4 = 0;
    for (i = 0; i < arg0->n; i++) {
        strcpy(D_80054B6C, text_get_string(arg0->items[i].id));
        text_to_lowercase(D_80054B6C);
        p->w[i] = text_measure_width(2, D_80054B6C);
    }
}
