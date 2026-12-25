/* race_pick_arcade_driver_name - Works out which name on the list belongs to an arcade rival, so that each difficulty has its own drivers. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
u8 race_get_difficulty(void);

u32 race_pick_arcade_driver_name(u32 arg0) {
    if (arg0 >= 6) {
        arg0 = 0;
    }
    if (race_get_difficulty() == 2) {
        return arg0;
    }
    if (race_get_difficulty() == 1) {
        return arg0 + 5;
    }
    return arg0 + 10;
}
