/* _dirFailAuto - Sony library function (LIBPAD). */
typedef unsigned char u8; typedef int s32;
typedef struct {
    u8 pad0[0x30]; u8 *unk30; u8 pad34; u8 unk35; u8 pad36[6]; u8 *unk3C; u8 pad40[6]; u8 unk46;
    u8 pad47[2]; u8 unk49; u8 unk4A; u8 pad4B; s32 unk4C; u8 pad50[0x98]; u8 unkE8;
} Pad;
extern void (*D_80049F18)();

void _dirFailAuto(Pad *arg0) {
    arg0->unk4C++;
    if (arg0->unk46 != 0) {
        if (arg0->unk46 == 1) {
            if (arg0->unk4A < 11) {
                arg0->unk4A++;
                return;
            }
            arg0->unk49 = 2;
            arg0->unk46 = 0xFF;
            return;
        }
        if (arg0->unk4A < 11) {
            arg0->unk4A++;
            return;
        }
        if (arg0->unk49 != 0) {
            D_80049F18(arg0);
        }
    }
    if (*arg0->unk3C != 0xF3) {
        arg0->unk30[0] = 0xFF;
        arg0->unk30[1] = 0;
        arg0->unkE8 = 0;
        arg0->unk35 = 0;
    }
}
