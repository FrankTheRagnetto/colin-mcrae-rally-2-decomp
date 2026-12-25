/* PadInitDirect - Sony library function (LIBPAD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct S { u8 p0[0xC]; s32 fC; struct S *f10; u8 p1[0x1C]; u8 *buf; u8 p2[0x29]; u8 m[6]; u8 p3[0x8D]; } S;
extern S *D_80049F48;
extern s32 D_80049F4C;
extern s32 D_80049F60;
void _padInitDirPort(void);

void PadInitDirect(u8 *arg0, u8 *arg1) {
    s32 i, j; S *p; u8 *q;

    D_80049F4C = 0;
    D_80049F60 = 0;
    _padInitDirPort();
    D_80049F48[0].buf = arg0; D_80049F48[1].buf = arg1;
    for (i = 0, p = D_80049F48; i < 2; i++, p++) {
        #define Q (*p)

        Q.fC = 0;
        Q.f10 = &Q;
        Q.buf[0] = 0xFF;
        Q.buf[1] = 0;
        q = Q.m; for (j = 5; j >= 0; j--) *q++ = 0xFF;
    }
    D_80049F4C = 1;
}

