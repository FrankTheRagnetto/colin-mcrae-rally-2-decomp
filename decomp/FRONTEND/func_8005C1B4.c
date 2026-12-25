/* menu_load_controller_options - When a controller's settings page opens, sets its switches from the saved choices and greys out those the plugged-in controller cannot use. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 unk0; u32 f0 : 16; u32 f16 : 1; u32 f17 : 15; u8 pad8[3]; s8 unkB; } Item;
typedef struct { s32 unk0; u32 f; } Conf;
extern s32 D_80090980;
extern s32 D_80090A84;
extern Conf D_8009A428;
extern u32 D_8009A42C;
Item *menu_find_line_by_tag(s32, s32);

void menu_load_controller_options(s32 arg0) {
    Item *s1;
    Item *s2;
    Item *s3;
    Item *s4;
    Item *s0;
    Item *s5;

    s1 = menu_find_line_by_tag(arg0, 1);
    s2 = menu_find_line_by_tag(arg0, 2);
    s3 = menu_find_line_by_tag(arg0, 3);
    s4 = menu_find_line_by_tag(arg0, 4);
    s0 = menu_find_line_by_tag(arg0, 6);
    s5 = menu_find_line_by_tag(arg0, 5);
    if (D_80090A84 == 2) {
        s1->unkB = (D_8009A428.f >> 2) & 1;
        s1->f16 = 1;
        s2->unkB = (D_8009A428.f >> 1) & 1;
        s2->f16 = 1;
        s3->unkB = (D_8009A428.f) & 1;
        s3->f16 = 1;
        s4->unkB = (D_8009A428.f >> 5) & 1;
        s4->f16 = 1;
        s0->f16 = 0;
    } else if (D_80090A84 == 4) {
        s1->unkB = 1;
        s1->f16 = 0;
        s2->unkB = 1;
        s2->f16 = 0;
        s3->unkB = 1;
        s3->f16 = 0;
        s4->unkB = 0;
        s4->f16 = 0;
        s0->f16 = 1;
    } else {
        s1->unkB = 0;
        s1->f16 = 0;
        s2->unkB = 0;
        s2->f16 = 0;
        s3->unkB = 0;
        s3->f16 = 0;
        s4->unkB = 0;
        s4->f16 = 0;
        s0->f16 = 0;
    }
    if (pad_can_vibrate(D_80090980) & 0xFF) {
        s5->unkB = (D_8009A42C >> 3) & 1;
        s5->f16 = 1;
    } else {
        s5->unkB = 0;
        s5->f16 = 0;
    }
}
