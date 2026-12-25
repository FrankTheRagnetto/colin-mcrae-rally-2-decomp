/* func_80043C44 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_8005A98C;
extern s32 D_8005A990;
extern s32 D_8005A994;
extern s32 D_8005A998;
extern volatile s32 D_8005A99C;
extern volatile s32 D_8005A9A0;
extern volatile s32 D_8005A9A4;
extern volatile s32 D_8005A9A8;
s32 TestEvent(s32);

s32 func_80043C44(void) {
    s32 r;

    do {
        r = D_8005A99C + (D_8005A9A0 << 1) + (D_8005A9A4 << 2) + (D_8005A9A8 << 3);
    } while (r == 0);
    TestEvent(D_8005A98C);
    TestEvent(D_8005A990);
    TestEvent(D_8005A994);
    TestEvent(D_8005A998);
    D_8005A99C = D_8005A9A0 = D_8005A9A4 = D_8005A9A8 = 0;
    return r >> 1;
}
