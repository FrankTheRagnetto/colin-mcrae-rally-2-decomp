/* race_fade_and_continue - The continue choice after a race: fades each screen to black, and while the first one is black leaves the results and moves on to the next stage or player. */
typedef unsigned char u8; typedef short s16; typedef int s32;
s16 car_get_count(void);
void race_leave_results(void);
void gfx_fade_out_and_in();

void race_fade_and_continue(void) {
    s32 i;
    s32 n;
    void (*cb)(void);

    i = 0;
    while (1) {
        n = (u8)i;
        if (n >= car_get_count()) break;
        cb = 0;
        if (n == 0) {
            cb = race_leave_results;
        }
        gfx_fade_out_and_in(n, cb, 0, 0);
        i++;
    }
}
