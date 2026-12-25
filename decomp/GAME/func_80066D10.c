/* race_restart_with_fade - The restart line of the pause menu: fades the picture to black and back, and starts the run again while the screen is black. */
typedef unsigned char u8; typedef short s16; typedef int s32;
s16 car_get_count(void);
void race_restart();
void gfx_fade_out_and_in();

void race_restart_with_fade(void) {
    u8 i;
    void (*cb)();

    for (i = 0; i < car_get_count(); i++) {
        cb = 0;
        if (i == 0) {
            cb = race_restart;
        }
        gfx_fade_out_and_in(i, cb, 0, 0);
    }
}
