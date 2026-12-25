/* race_get_elapsed_time - Turns the number of race steps so far into time, in hundredths of a second. */
typedef unsigned int u32;
extern u32 D_800DA2B0;

u32 race_get_elapsed_time(void) {
    return (D_800DA2B0 * 0xC8) / 60;
}
