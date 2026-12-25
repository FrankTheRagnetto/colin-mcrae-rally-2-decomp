/* _padClrIntSio0 - Sony library function (LIBPAD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 st; } Irq;
typedef struct { u16 pad0[2]; volatile u16 unk4; u16 pad6[2]; volatile u16 unkA; } Regs;
extern Irq *D_80049F88;
extern Regs *D_80049F8C;
s32 _padChkRC2wait(void);

s32 _padClrIntSio0(void) {
    D_80049F88->st = ~0x80;
    while (D_80049F8C->unk4 & 0x80) {
        if (_padChkRC2wait() != 0) {
            return 0;
        }
    }
    D_80049F8C->unkA |= 0x10;
    return 1;
}
