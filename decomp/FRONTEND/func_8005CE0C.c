/* menu_start_button_capture - Starts changing the button of the chosen action: the row shows a prompt and the page stops moving until a button is pressed. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
typedef struct { u8 pad[7]; u8 unk7; } A;
typedef struct { u8 pad[8]; s16 unk8; } B;
void pad_read_controller();
void menu_set_allowed_controls();
extern s32 D_80090980;
extern s8 D_80090A88;
extern u8 D_80090A89;
extern B *D_80090A8C;

void menu_start_button_capture(A *arg0, B *arg1) {
    pad_read_controller(D_80090980);
    D_80090A88 = 1;
    D_80090A89 = arg0->unk7;
    D_80090A8C = arg1;
    arg1->unk8 = 9;
    menu_set_allowed_controls(arg0, 0, 0, 0, 0);
}
