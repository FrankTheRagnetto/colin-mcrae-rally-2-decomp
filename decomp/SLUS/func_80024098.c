/* race_get_championship_driver_at_place - Tells which competitor holds a given place in the championship. */
typedef signed char s8; typedef int s32;
extern s8 D_80050640[];
s8 race_get_championship_driver_at_place(s32 arg0) {
    return D_80050640[arg0];
}
