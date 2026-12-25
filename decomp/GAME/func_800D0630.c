/* car_get_wheel_long_slip - Tells how much one wheel is slipping lengthwise, as when it spins or locks, from 0 to 1; small slips are ignored. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x824]; s32 v[4]; } Car;
extern Car *D_800DE5D0[];
s32 car_get_wheel_long_slip(s32 arg0, s32 arg1) {
    s32 v = __builtin_abs(D_800DE5D0[arg0]->v[arg1]) - 0x2666;
    if (v < 0) {
        v = 0;
    }
    if (v > 0) {
        if (v <= 0xFFFF) {
            return v;
        }
        return 0x10000;
    }
    return 0;
}
