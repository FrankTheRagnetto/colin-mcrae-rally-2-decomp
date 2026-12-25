/* pad_detect_type - Checks whether one controller is plugged in and what kind it is, and clears its buttons and sticks. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { u8 status, id; u8 d[6]; } Sub;
typedef struct { u8 status, id; Sub tap[4]; } Raw;
typedef struct { s32 a, b; } Pair;
typedef struct { s32 kind, x4, x8, xC, x10, x14; Pair m[4]; u8 pad[0x34]; } Pad;
extern Pad D_80057EC4[];
extern Raw D_80058294[];

s32 pad_detect_type(s32 arg0) {
    s32 port = arg0 & 1;
    Raw *base = D_80058294;
    Raw *raw = &base[port];
    Pad *p = &D_80057EC4[arg0];
    s32 slot = arg0 / 2;
    s32 type = raw->id >> 4;
    s32 ret = 0;
    s32 i;

    if (raw->status != 0xFF) {
        if (type == 8) {
            Sub *sub = &D_80058294[port].tap[slot];
            type = sub->id >> 4;
            if (sub->status != 0xFF && type == 4) {
                ret = 1;
                p->kind = 0;
                p->x14 = 14;
            }
        } else if (arg0 < 2) {
            switch (type) {
            case 4:
                ret = 1;
                p->kind = 0;
                p->x14 = 14;
                break;
            case 7:
                p->kind = 2;
                for (i = 0; i < 4; i++) {
                    p->m[i].b = 0; p->m[i].a = 0;
                }
                ret = 1;
                break;
            case 2:
                p->kind = 4;
                for (i = 0; i < 4; i++) {
                    p->m[i].b = 0;
                    p->m[i].a = 0;
                }
                ret = 1;
                break;
            }
        }
    }
    p->x4 = 0;
    p->x8 = 0;
    return ret;
}
