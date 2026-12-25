/* pad_detect_all - Forgets every controller, then looks at all eight places again and reports which ones are plugged in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 unk0, unk4, unk8; u8 padC[0x60]; } Slot;
extern Slot D_80057EC4[];
extern Slot D_80058224;
u8 pad_detect_type(s32);

s32 pad_detect_all(void) {
    s32 i;
    s32 r;

    r = 0;
    for (i = 0; i < 8; i++) {
        D_80057EC4[i].unk0 = -1;
        D_80057EC4[i].unk4 = 0;
        D_80057EC4[i].unk8 = 0;
    }
    D_80058224.unk0 = -1;
    D_80058224.unk4 = 0;
    D_80058224.unk8 = 0;
    for (i = 0; i < 8; i++) {
        if (pad_detect_type(i) != 0) {
            r |= 1 << i;
        }
    }
    return r;
}
