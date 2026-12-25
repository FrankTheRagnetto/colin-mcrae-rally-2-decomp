/* race_find_place_of_car - Finds in which place a given car finished, counting from 0, or minus one if it is not in the finishing order. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
u8 race_get_car_count(void);
s32 race_get_finisher_at_place(s32);

s32 race_find_place_of_car(s32 arg0) {
    s32 i;

    i = 0;
    while (1) {
        if (i >= race_get_car_count()) {
            return -1;
        }
        if (race_get_finisher_at_place(i) == arg0) {
            return i;
        }
        i++;
    }
}
