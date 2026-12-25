/* menu_build_stage_turns_page - Sets up the same question, split screen or taking turns, for the third rally mode; with one controller only taking turns is possible. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[7]; u8 unk7; u8 pad8[12]; u32 unk14; } W;
extern u8 D_8009EF8C[];
extern W D_8009FFDC;
extern u8 D_800A01AC[];
void menu_draw_turns_choice();
void menu_allow_split_screen_row();
void menu_choose_play_together_or_turns();
void menu_init_page();
void menu_add_page_line();
void menu_set_page_hooks();
void menu_finish_page();
u32 pad_get_connected_mask();

void menu_build_stage_turns_page(u8 arg0) {
    menu_init_page(&D_8009FFDC, 0, 0x1E, 0, D_8009EF8C, 0, 1, 0, 1);
    menu_add_page_line(&D_8009FFDC, 0, 0xBC, D_800A01AC, menu_choose_play_together_or_turns, -1);
    menu_add_page_line(&D_8009FFDC, 0, 0xBD, D_800A01AC, menu_choose_play_together_or_turns, -1);
    menu_set_page_hooks(&D_8009FFDC, 0, menu_allow_split_screen_row, menu_draw_turns_choice, 0);
    menu_finish_page(&D_8009FFDC, 0);
    if (pad_get_connected_mask() >= 2) {
        D_8009FFDC.unk7 = arg0;
        D_8009FFDC.unk14 |= 0x10000;
    } else {
        D_8009FFDC.unk7 = 1;
        D_8009FFDC.unk14 &= ~0x10000;
    }
}
