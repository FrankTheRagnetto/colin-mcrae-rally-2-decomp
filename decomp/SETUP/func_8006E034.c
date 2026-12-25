/* menu_prepare_setup_slider - Prepares the slider for the chosen car set-up item: how many positions it has and which one is set now. */
typedef int s32; typedef unsigned char u8;
typedef struct { u8 pad0[0x10]; struct { u8 pad[0xB]; u8 val; u8 pad2[8]; } e[1]; } A;
typedef struct { u8 pad[0x1A]; u8 kind; u8 id; } B;
void *menu_service_get_main(void);
B *menu_service_get_setup_page(void);
s32 menu_find_line_index(void *, s32);
s32 menu_get_service_player(void);
u8 menu_get_setup_item(s32, s32);

void menu_prepare_setup_slider(void) {
    A *a = menu_service_get_main();
    s32 t = a->e[menu_find_line_index(menu_service_get_main(), 1)].val;
    B *b;

    switch (t) {
    case 0:
        menu_service_get_setup_page()->kind = 7;
        break;
    case 1:
        menu_service_get_setup_page()->kind = 5;
        break;
    case 2:
        menu_service_get_setup_page()->kind = 0xB;
        break;
    case 3:
        menu_service_get_setup_page()->kind = 0xB;
        break;
    case 4:
        menu_service_get_setup_page()->kind = 0xB;
        break;
    case 5:
        menu_service_get_setup_page()->kind = 0xB;
        break;
    case 6:
        menu_service_get_setup_page()->kind = 0xB;
        break;
    }
    b = menu_service_get_setup_page();
    b->id = menu_get_setup_item(menu_get_service_player(), t);
}
