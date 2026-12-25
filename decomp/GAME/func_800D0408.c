/* car_get_wheel_slide - Tells how much one wheel of the first car is sliding, sideways or lengthwise, from 0 (gripping) to 1; small slips are ignored. */
typedef int s32; typedef unsigned char u8;
#define ABS(x) ((x) < 0 ? -(x) : (x))
typedef struct { u8 pad[0x824]; s32 unk824[4]; s32 unk834[4]; } P;
extern P *D_800DE5D0[];
s32 math_div_fixed();

s32 car_get_wheel_slide(s32 arg0, s32 arg1) {
    s32 a;
    s32 b;
    P *p;

    if (arg0 <= 0) {
        p = D_800DE5D0[arg0];
        a = p->unk834[arg1];
        if (a < 0) {
            a = -a;
        }
        a -= 0xCCC;
        if (a < 0) {
            a = 0;
        }
        b = ABS(p->unk824[arg1]) - 0x2666;
        if (b < 0) {
            b = 0;
        }
        if (a < b) {
            a = b;
        }
        if (a < 0) {
            a = -a;
        }
        if (a > 0) {
            goto calc;
        }
    }
    return 0;
calc:
    a = math_div_fixed(a, 0x10000);
    if (a <= 0xFFFF) {
        return a;
    }
    return 0x10000;
}
