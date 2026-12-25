/* car_has_adjustable_part - Tells whether a car model has a given part: only two parts are ever missing on some cars, the turbo and the adjustable power split. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
u8 car_has_turbo(s32);
u8 car_has_adjustable_drive_split(s32);
s32 car_has_adjustable_part(s32 arg0, s32 arg1) {
    u8 ret = 1;
    if (arg0 == 2) {
        ret = car_has_turbo(arg1) != 0;
    } else if (arg0 == 4) {
        if (!car_has_adjustable_drive_split(arg1)) {
            ret = 0;
        }
    }
    return ret;
}
