/* func_80037E7C -  (a best reading, not sure) */
typedef int s32; typedef unsigned char u8;
typedef struct Pad {
    u8 pad0[0x10]; struct Pad *unk10; u8 pad14[0x1C]; u8 *unk30; u8 pad34[3];
    u8 unk37; u8 unk38; u8 unk39; u8 pad3A[2]; u8 *unk3C;
} Pad;
extern s32 (*D_80049F1C)();
extern void (*D_80049F20)();
extern s32 D_80049F60;
extern s32 D_80049F98;
s32 _padSioRW2();

s32 func_80037E7C(Pad *arg0) {
    s32 a;
    s32 k;
    s32 r;

    a = 0;
    if (D_80049F60 != 0) {
        k = *arg0->unk3C;
        if ((k >> 4) == 8) {
            a = arg0->unk37 == 0;
        }
    }
    D_80049F98 = a;
    if (a == 0 && arg0->unk37 == 0 && arg0->unk38 == 0 && (arg0 == arg0->unk10 || arg0->unk39 == 0) && *arg0->unk30 == 0) {
        D_80049F20(arg0);
    }
{ r = _padSioRW2(arg0, D_80049F1C(arg0, D_80049F98) & 0xFF); return r != 0x5A && r != 0 && r >= 0 ? -4 : r; }

}
