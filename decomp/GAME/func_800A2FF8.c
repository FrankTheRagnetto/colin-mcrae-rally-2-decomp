/* car_has_narrow_tyres - Tells whether a car runs on the narrow kind of tyre, which makes its wheels and tyre marks thinner. Three car models and one cheat are left out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 pad0[0xABB]; s8 unkABB; u8 padABC[0xD]; u8 unkAC9; } Car;
u8 race_is_cheat_on(s32);

s32 car_has_narrow_tyres(Car *arg0) {
    if (race_is_cheat_on(6) == 0 && arg0->unkAC9 == 6) {
        if (arg0->unkABB != 11 && arg0->unkABB != 8 && arg0->unkABB != 10) {
            return 1;
        }
    }
    return 0;
}
