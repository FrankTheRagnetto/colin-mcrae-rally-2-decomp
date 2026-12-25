/* car_drop_bumper_side - Once a loose bumper is damaged beyond 80 percent, frees one end of it so that it hangs from the other; the damage of the two wheels beside it decides which end. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[0x240]; s32 w[4]; } A;
typedef struct { u8 p0[0x18]; s32 u18; u8 p1[8]; s32 u24; u8 p2[0x24]; u32 u4C; u8 p3[4]; s16 u54; } B;
extern u8 D_800DA500[];
extern A *D_800DA544;
extern B *D_800DA548;

void car_drop_bumper_side(void) {
    s32 b, a;

    if (D_800DA544->w[D_800DA500[(D_800DA548->u4C >> 4) & 0xF]] > 0xCCCC) {
        if ((D_800DA548->u4C & 0xF0) == 0x10) {
            a = 2;
            b = 3;
        } else {
            a = 0;
            b = 1;
        }
        if (D_800DA544->w[a] > D_800DA544->w[b]) {
            D_800DA548->u24 -= D_800DA548->u18;
        } else {
            D_800DA548->u24 += D_800DA548->u18;
        }
        D_800DA548->u54 = 0;
        D_800DA548->u4C |= 2;
    }
}
