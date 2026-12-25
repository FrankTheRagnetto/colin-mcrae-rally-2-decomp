/* race_clear_split_recording_flags - Clears the marks saying the two drivers on the stage have finished, so their split times are recorded again. */
typedef signed char s8; typedef int s32;
extern s8 D_800E2B70[];

void race_clear_split_recording_flags(void) {
    s32 i = 1;
    s8 *p = D_800E2B70;

    p += i;
    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}
