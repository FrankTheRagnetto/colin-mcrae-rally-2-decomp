/* menu_update_language_page - Runs the language choice page: slides the names and, if no language was ever chosen and nobody touches the pad for 1800 updates (about half a minute), goes on to the main menu by itself. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a,b,c; } S; S *pad_get_state();
extern s32 D_80098844; extern u8 D_8009B0EC[];
void menu_update_language_page(void) { menu_slide_title(D_8009B0EC);
 if (D_80098844 > 0) { D_80098844--; if (D_80098844 <= 0) menu_request_page(menu_get_main_page());
 if (pad_get_state(0)->c != 0) D_80098844 = 0x708; } }
