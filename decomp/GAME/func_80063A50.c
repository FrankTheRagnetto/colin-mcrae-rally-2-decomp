/* menu_build_pause_options - Builds the options page of the pause menu and hides the split-screen layout choice when the screen is not split. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8; typedef short s16; typedef signed char s8;
typedef struct { u32 lo : 16; u32 a : 1; u32 b : 1; u32 hi : 14; s16 type; u8 pad[0xE]; } Item;
typedef struct { u8 pad[6]; s8 n; u8 pad2[0xD]; Item item[1]; } Menu;
extern u8 D_800D91AC[];
extern Menu D_800D937C;
extern u8 D_800D9ABC[];
extern u8 D_800D9C8C[];
void menu_draw_pause_options(void);
void menu_load_display_options(void);
void menu_apply_display_options(void);
void menu_init_page(Menu *, s32, s32, s32, void *, s32, s32, s32, s32);
void menu_add_page_line(Menu *, s32, s32, void *, void *, s32);
void menu_add_value_line(Menu *, s32, s32, s32, s32, s32, s32, s32, s32);
void menu_set_page_hooks(Menu *, void *, s32, void *, s32);
void menu_finish_page(Menu *, s32);
u8 gfx_is_split_screen(void);

void menu_build_pause_options(void) {
    s32 i;

    menu_init_page(&D_800D937C, 0, 0, 0, D_800D91AC, 0, 1, 0, 1);
    menu_add_page_line(&D_800D937C, 0, 0x33, D_800D9C8C, 0, 0);
    menu_add_page_line(&D_800D937C, 0, 0x5C, D_800D9ABC, 0, 1);
    menu_add_value_line(&D_800D937C, 0, 0x35, 2, 0, 0, 0, 0, 2);
    menu_add_value_line(&D_800D937C, 0, 0x39, 2, 0, 0, 0, 0, 4);
    menu_add_page_line(&D_800D937C, 0, 0x3B, D_800D91AC, menu_apply_display_options, -1);
    menu_set_page_hooks(&D_800D937C, menu_load_display_options, 0, menu_draw_pause_options, 0);
    menu_finish_page(&D_800D937C, 0);
    if (!gfx_is_split_screen()) {
        for (i = 0; i < D_800D937C.n; i++) {
            if (D_800D937C.item[i].type == 2) {
                D_800D937C.item[i].a = 0;
                D_800D937C.item[i].b = 0;
            }
        }
    }
}
