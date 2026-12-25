/* race_fade_and_restart - The restart choice after a race: fades each screen to black, and starts again while the first one is black. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
void race_restart_when_dark();
s16 car_get_count(void);
void gfx_fade_out_and_in(s32, void (*)(), s32, s32);
void race_fade_and_restart(void) {
    u8 i;
    for (i = 0; i < car_get_count(); i++) {
        gfx_fade_out_and_in(i, i == 0 ? race_restart_when_dark : 0, 0, 0);
    }
}
