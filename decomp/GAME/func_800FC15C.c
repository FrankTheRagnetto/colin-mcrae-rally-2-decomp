/* race_start_knockout_match - After the screen has faded out, sends every player from the knockout screen into the next match and sets the screen's step for their return. (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
extern s32 D_800D725C;
extern u8 *D_800E18F4;
extern u8 D_800E18FB[];
void sys_request_state_change(u8 *, u8, s32, s32);
void race_clear_knockout_match_set_up(void);
void menu_start_slide(u8 *, s32, s32, s32, s32, s32, s32);

void race_start_knockout_match(void) {
    s32 i;

    for (i = 0; i < *D_800E18F4; i++) {
        sys_request_state_change(D_800E18F4, i, 0, 2);
    }
    race_clear_knockout_match_set_up();
    D_800D725C = 5;
    menu_start_slide(D_800E18FB, 2, 7, 0, 0, 0x10000, 0);
}
