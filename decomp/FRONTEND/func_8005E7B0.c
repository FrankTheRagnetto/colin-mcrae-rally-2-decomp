/* save_format_card - Formats the memory card and tells the player whether it worked, then carries on with saving or gives up. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
extern s32 D_80090AAC;
extern s32 D_80090AB0;
extern s32 D_80090AB4;
extern u8 D_80090AD1;
extern s32 D_80090AD4;
extern s32 D_80090AE4;
extern s32 D_80090AE8;
extern u8 D_80090AF8[];
extern u8 *D_8009A570;
u8 *text_get_string(s32);
s32 save_format_card_slot(s32);
void sprintf();

static inline void show(u8 *fmt, s32 next, s32 secs, s32 z) {
    D_80090AD4 = next;
    D_80090AE4 = secs;
    D_80090AE8 = z;
    D_8009A570 = D_80090AF8;
    sprintf(D_80090AF8, fmt, D_80090AB4 + 1, D_80090AB4 + 1);
    if (D_80090AE4 > 0) {
        D_80090AE4 *= 60;
    }
    D_80090AAC = 1;
    D_80090AB0 = 1;
}

void save_format_card(s32 arg0, s32 arg1) {
    s32 t = save_format_card_slot(D_80090AB4);

    if (t < 8) {
    if (t < 2) {
    switch (t) {
    case 0:
        show(text_get_string(0x105), arg0, 2, 0);
        return;
    case 1:
        if (D_80090AD1) {
            show(text_get_string(0xF9), arg1, -1, 0);
        } else {
            show(text_get_string(0xFA), arg1, -1, 0);
        }
        return;
    }
    }
    }
        show(text_get_string(0x106), arg1, -1, 0);
}
