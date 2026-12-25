/* menu_draw_service_start_message - Shows a centred message on the fourth page of the service area, the one that ends a player's turn there, with button signs suited to the pad in use. (a best reading, not sure) */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[4]; s16 w; s16 h; } Screen;
extern Screen *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80075D9C[];
extern u8 D_80075DAC[];
s32 menu_get_service_player(void);
u32 pad_get_connected_mask(void);
u8 race_is_taking_turns(void);
u8 *text_get_string(s32);
void sprintf(u8 *, u8 *);
void text_swap_button_names(u8 *, s32);
s32 text_measure_width(s32, u8 *);
void text_draw_typed(s32, s32, s32, u8 *, s16, s16, u8 *, u8 *, s32);

void menu_draw_service_start_message(void) {
    s32 port = 0;
    s32 x;

    if (menu_get_service_player() == 1 && pad_get_connected_mask() >= 2) {
        port = race_is_taking_turns() == 0;
    }
    sprintf(D_80054B6C, text_get_string(0x12D));
    text_swap_button_names(D_80054B6C, port);
    x = text_measure_width(4, D_80054B6C);
    x = D_80049A00->w / 2 - x / 2;
    text_draw_typed(4, 4, 0, D_80054B6C, x, D_80049A00->h / 2,
                  D_80075D9C, D_80075DAC, 0x11);
}
