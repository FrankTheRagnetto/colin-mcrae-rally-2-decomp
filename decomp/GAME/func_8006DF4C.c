/* race_get_countdown_time - Tells how far the five-second countdown has got, in hundredths of a second, never more than 4.99 seconds. */
typedef unsigned int u32;
extern u32 D_800DA2AC;

u32 race_get_countdown_time(void) {
    if (D_800DA2AC >= 500) {
        return 499;
    }
    return D_800DA2AC;
}
