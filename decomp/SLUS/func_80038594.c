/* _padInitDirPort - Sony library function (LIBPAD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct S { u8 p0[0x3C]; u8 *a; u8 *b; u8 p3[0xAC]; } S;
extern S D_8005948C[2];
extern u8 D_8005966C[2][0x23];
extern u8 D_800596B4[2][0x23];
extern S *D_80049F48;
void bzero(void *, s32);
extern void (*D_80049F14)(); void func_800386EC();
extern void (*D_80049F18)(); void func_80038684();
extern void (*D_80049F1C)(); void func_800387F0();
extern void (*D_80049F20)(); void func_800388AC();
extern void (*D_80049F28)(); void func_80038B28();
extern void (*D_80049F38)(); void func_800387E0();
extern void (*D_80049F2C)(); void func_80038B48();
extern void (*D_80049F30)(); void func_80038FA4();
extern void (*D_80049F34)(); void func_80038C58();

#define P(i) D_8005948C[i]
void _padInitDirPort(void) {
    u8 *q, *r;
    bzero(D_8005948C, 0x1E0);
    q = D_8005966C[0]; r = D_800596B4[0]; P(0).a = q; q += 0x23; P(0).b = r; r += 0x23; P(1).a = q;
    D_80049F14 = func_800386EC;
    D_80049F18 = func_80038684;
    D_80049F1C = func_800387F0;
    D_80049F20 = func_800388AC;
    D_80049F28 = func_80038B28;
    D_80049F38 = func_800387E0;
    D_80049F2C = func_80038B48;
    D_80049F30 = func_80038FA4;
    D_80049F48 = D_8005948C;
    P(1).b = D_800596B4[1];
    D_80049F34 = func_80038C58;
}

