/* menu_draw_graphics_placeholder - Draws a page holding nothing but the word Graphics, centred at the top: it looks like an options page that was never finished. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 q[4]; s16 w; } S;
extern S *D_80049A00; extern u8 D_8005B348[], D_80091974[];
void menu_draw_graphics_placeholder(void) { text_draw_string(1, D_8005B348, D_80049A00->w / 2, 0xA, D_80091974, 0xA); }
