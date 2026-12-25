/* text_swap_button_names - Changes the button signs inside a message when the player uses a neGcon, the twisting controller, so the text shows that controller's own buttons. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
void text_swap_button_names(s8 *arg0, s32 arg1) {
    s32 i;

    if ((pad_get_type(arg1) ^ 4) == 0) {
        for (i = 0; i < strlen(arg0); i++) {
            switch (arg0[i]) {
            case -0x5D:
                arg0[i] = 'B';
                break;
            case '@':
                arg0[i] = 'A';
                break;
            case '#':
                arg0[i] = '{';
                break;
            case '$':
                arg0[i] = '{';
                break;
            }
        }
    }
}
