/* func_80037CF8 -  (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0xC]; s32 unkC; u8 pad10[0x27]; u8 unk37; } Pad;
extern s32 (*D_80049F2C)();
extern void (*D_80049F40)();
extern void (*D_80049F44)();
extern s32 D_80049F50;
extern s32 D_80049F54;
extern s32 D_80049F64;
extern s32 D_80049F94;
void _padSioRW2(Pad *, s32);

void func_80037CF8(Pad *arg0) {
    if (D_80049F54 == D_80049F64 && D_80049F50 != 0) {
        D_80049F44();
        D_80049F40();
    }
    if (D_80049F94 != 0) {
        D_80049F2C(arg0->unkC);
        D_80049F2C(arg0->unkC + 0xF0);
    }
    if (arg0->unk37 == 0) {
        _padSioRW2(arg0, 0x42);
    } else {
        _padSioRW2(arg0, arg0->unk37);
    }
}
