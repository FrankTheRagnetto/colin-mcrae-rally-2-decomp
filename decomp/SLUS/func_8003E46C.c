/* PadInfoMode - Sony library function (LIBPAD). */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
typedef struct { u16 *modes; u8 p4[0x48]; s32 x4C; u8 p50[0x93]; u8 xE3; u8 xE4; u8 pE5; u16 xE6; u8 xE8; } Pad;
extern Pad *(*D_80049F28)(s32);

s32 PadInfoMode(s32 port, s32 term, s32 offs) {
    Pad *p = D_80049F28(port);

    switch (term) {
    case 1:
        return p->xE8;
    case 2:
        return p->xE6;
    case 3:
        return p->xE4;
    case 4:
        if (offs < 0) {
            return p->xE3;
        }
        if (offs < p->xE3) {
            return p->modes[offs];
        }
        break;
    case 100:
        return p->x4C;
    }
    return 0;
}
