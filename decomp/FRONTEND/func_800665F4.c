/* menu_enable_card_entries - Lets the player choose the first three lines of one menu only if at least one memory card slot has a usable card. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 a:16; u32 flag:1; u32 b:15; s32 pad[4]; } E;
typedef struct { s32 pad[5]; E e[3]; } M;
s32 save_get_card_state(s32);
M *menu_get_load_driver_page(void);
void menu_enable_card_entries(void) {
    u8 ok = 1;
    s32 i;
    s32 j;
    for (i = 0; i < 2; i++) {
        if (save_get_card_state(i) == 3) {
            ok = 0;
        }
    }
    if (ok) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 3; j++) {
                menu_get_load_driver_page()->e[j].flag = 0;
            }
        }
    } else {
        for (j = 0; j < 3; j++) {
            menu_get_load_driver_page()->e[j].flag = 1;
        }
    }
}
