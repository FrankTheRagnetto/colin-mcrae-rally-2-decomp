/* menu_open_button_layout - When the button page opens, cancels any unfinished button choice and makes the page answer to the controller normally again. */
typedef int s32; typedef signed char s8; typedef short s16; typedef unsigned char u8;
typedef struct { u8 pad[8]; s16 unk8; } T;
extern s8 D_80090A88;
extern s8 D_80090A89;
extern T *D_80090A8C;
void menu_set_allowed_controls();

void menu_open_button_layout(s32 arg0) {
    T *t = D_80090A8C;

    D_80090A88 = 0;
    D_80090A89 = 0;
    D_80090A8C = 0;
    t->unk8 = 8;
    menu_set_allowed_controls(arg0, 1, 1, 1, 1);
}
