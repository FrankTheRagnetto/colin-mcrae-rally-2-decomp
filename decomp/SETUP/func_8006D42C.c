/* menu_draw_service_save_message - Shows a centred message on the page of the service area that saves the game, with button signs suited to the pad in use. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } Rec;
extern Rec *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80075D9C[];
extern u8 D_80075DAC[];
s32 menu_get_service_player(void);
u32 pad_get_connected_mask(void);
u8 race_is_taking_turns(void);
s32 text_get_string(s32);
void sprintf(u8 *, s32);
void text_swap_button_names(u8 *, s32);
s32 text_measure_width(s32, u8 *);
void text_draw_typed(s32, s32, s32, u8 *, s16, s16, u8 *, u8 *, s32);

void menu_draw_service_save_message(void) {
    s32 var_s1;
    s32 w; s32 t;
    s32 x;

    var_s1 = 0;
    if ((menu_get_service_player() == 1) && (pad_get_connected_mask() >= 2U)) {
        var_s1 = race_is_taking_turns() == 0;
    }
    sprintf(D_80054B6C, text_get_string(0x12E));
    text_swap_button_names(D_80054B6C, var_s1);
    x = text_measure_width(4, D_80054B6C); x = D_80049A00->w / 2 - x / 2;
    text_draw_typed(4, 4, 0, D_80054B6C, x, D_80049A00->h / 2, D_80075D9C, D_80075DAC, 0x11);
}

