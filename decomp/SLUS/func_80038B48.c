/* func_80038B48 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct Obj {
    u8 pad0[0x14]; void (*unk14)(struct Obj *); u8 pad18[0x24]; u8 *unk3C; u8 pad40[6]; u8 unk46; u8 pad47[2]; u8 unk49;
    u8 pad4A[0x9E]; u8 unkE8;
} Obj;
extern void (*D_80049F18)(Obj *);
void _padCmdParaMode(Obj *, s8);
void _padSendAtLoadInfo(Obj *);

s32 func_80038B48(Obj *arg0) {
    if (*arg0->unk3C == 0xF3) {
        if (arg0->unkE8 == 0) {
            _padCmdParaMode(arg0, 0);
            goto end;
        }
        if (arg0->unk46 != 0xFF) {
            if (arg0->unk49 == 2) {
                D_80049F18(arg0);
            }
        } else {
            goto call0;
        }
    }
    switch (arg0->unk46) {
    case 1:
        _padCmdParaMode(arg0, 1);
        break;
    case 0xFE:
    call0:
        _padCmdParaMode(arg0, 0);
        break;
    case 0xFF:
    case 0:
        return 0;
    default:
        if (arg0->unk14 != 0) {
            arg0->unk14(arg0);
        } else {
            _padSendAtLoadInfo(arg0);
        }
        break;
    }
end:
    return 0;
}
