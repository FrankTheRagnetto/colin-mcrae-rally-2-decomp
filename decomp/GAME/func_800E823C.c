/* math_get_direction_angle - Gives the compass-like direction, in degrees, of a line from its two ground distances. */
typedef int s32; typedef unsigned int u32; typedef short s16;
extern s16 D_800E76E4[];
s32 math_div_fixed();

s32 math_get_direction_angle(s32 arg0, s32 arg1) {
    s16 r;
    s32 a;
    s32 v;

    if ((u32)(arg1 + 0xF) < 0x1F) {
        return arg0;
    }
    a = math_div_fixed(arg0, arg1) >> 0xC;
    if (a < 0) {
        if (-a >= 0x100) {
            r = -0x400;
        } else {
            r = -D_800E76E4[-a];
        }
    } else if (a >= 0x100) {
        r = 0x400;
    } else {
        r = D_800E76E4[a];
    }
    v = r * 0x1680;
    if (arg1 < 0) {
        v += 0xB40000;
    }
    return v;
}
