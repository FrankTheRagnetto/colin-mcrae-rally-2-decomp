/* menu_draw_help_line - Writes the help line at the bottom of a menu screen, with the right button symbols for the controller in use, steady or gently pulsing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { u8 pad0[4]; s16 w; s16 h; } Screen;
typedef struct { u8 r, g, b, a; } Color;
extern Screen *D_80049A00;
extern u8 D_80054B6C[];
extern Color D_80091978;
extern Color D_800987DC;
extern u8 D_800987E0;
extern s8 D_8009A820;
void sprintf(u8 *, u8 *);
s32 menu_get_active_pad(void);
void text_swap_button_names(u8 *, s32);
void text_draw_string(s32, u8 *, s16, s16, Color *, s32);

void menu_draw_help_line(u8 *arg0, s32 arg1) {
    if (arg0 != 0) {
        if (arg1 == 0) {
            if (D_800987E0 != 0) {
                if (++D_8009A820 > 32) {
                    D_8009A820--;
                    D_800987E0 = 0;
                }
            } else {
                if (--D_8009A820 < -32) {
                    D_8009A820++;
                    D_800987E0 = 1;
                }
            }
            D_800987DC.r = D_80091978.r + D_8009A820;
            D_800987DC.g = D_80091978.g + D_8009A820;
            D_800987DC.b = D_80091978.b + D_8009A820;
            D_800987DC.a = D_80091978.a;
        } else {
            D_8009A820 = 0;
            D_800987E0 = 1;
            D_800987DC.r = D_80091978.r;
            D_800987DC.g = D_80091978.g;
            D_800987DC.b = D_80091978.b;
            D_800987DC.a = D_80091978.a;
        }
        sprintf(D_80054B6C, arg0);
        text_swap_button_names(D_80054B6C, menu_get_active_pad());
        text_draw_string(1, D_80054B6C, (D_80049A00->w * 0x66) / 640, (D_80049A00->h * 0x180) / 480 + (s16)((D_80049A00->h * 64) / 480 - 6), &D_800987DC, 0x11);
    }
}
