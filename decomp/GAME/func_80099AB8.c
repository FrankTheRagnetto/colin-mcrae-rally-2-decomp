/* car_disable_all_damage - Turns denting off for all six cars, before the cars of the race are loaded and the right ones are turned back on. */
typedef signed char s8; typedef int s32;
extern s8 D_800DB6E0[];

void car_disable_all_damage(void) {
    s32 i;
    s8 *p;

    i = 5;
    p = D_800DB6E0;
    p += i;
    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}
