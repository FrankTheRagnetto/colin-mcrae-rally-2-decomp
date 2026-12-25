/* func_80037CB0 -  (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x3C]; u8 *unk3C; } Pad;
extern s32 (*D_80049F2C)(Pad *);
extern s32 D_80049F94;
void _padSioRW(Pad *, s32);

void func_80037CB0(Pad *arg0) {
    D_80049F94 = D_80049F2C(arg0);
    *arg0->unk3C = 0;
    _padSioRW(arg0, -2);
}
