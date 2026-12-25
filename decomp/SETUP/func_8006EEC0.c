/* menu_service_confirm_quit - In the service area, when the player answers the quit question with its first choice, shows all text at once and arranges leaving the rally on the next screen refresh. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 q[0x18]; struct {u8 a[3],b; u8 c[16];} e[1]; } S;
extern s32 D_80077C38;
void menu_service_confirm_quit(S *p) { if (p->e[menu_find_line_index(p, 5)].b == 0) { menu_finish_all_effects(); D_80077C38 = 1; } }
