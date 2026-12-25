/* text_register_menu_fonts - Makes room for four fonts and hands the four menu fonts, already in memory, to the text drawing code. (a best reading, not sure) */
typedef int s32;
extern s32 D_80090EE8;
extern s32 D_80090EEC;
extern s32 D_80090EF0;
extern s32 D_80090EF4;
extern s32 D_800B3930[4];
s32 text_init_fonts(s32);
void text_register_font(s32, s32, s32);

s32 text_register_menu_fonts(void) {
    s32 ret;

    if (text_init_fonts(4) == -1) {
        ret = 0;
    } else {
        text_register_font(D_800B3930[0], D_80090EE8, 0);
        text_register_font(D_800B3930[1], D_80090EEC, 1);
        text_register_font(D_800B3930[2], D_80090EF0, 2);
        text_register_font(D_800B3930[3], D_80090EF4, 3);
        ret = 1;
    }
    return ret;
}
