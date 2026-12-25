/* car_set_lights - Switches one kind of car light on or off, separately for the left and right side. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x90]; u8 a[4]; u8 b[4]; u8 maskA; u8 maskB; u8 merge; } Pad;
extern Pad *D_800D8F2C[];

void car_set_lights(s32 arg0, u8 arg1, u8 arg2, s32 mask) {
    Pad *p = D_800D8F2C[arg0];

    if (arg1) {
        s32 v = mask; v |= p->maskA; p->maskA = v;
    } else {
        p->maskA &= ~mask;
    }
    if (arg2) {
        s32 v = p->maskB; p->maskB = mask | v;
    } else {
        p->maskB &= ~mask;
    }
}
