/* PadSetActAlign - Sony library function (LIBPAD). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 pad0[0x14]; void (*unk14)(void); void (*unk18)(void); s32 unk1C; s32 unk20; u8 pad24[0x22]; u8 unk46; } Pad;
extern Pad *(*D_80049F28)(s32);
extern s32 (*D_80049F30)(Pad *);
void func_8003E784(void);
void func_8003E7AC(void);

s32 PadSetActAlign(s32 arg0, s32 arg1) {
    Pad *p;

    p = D_80049F28(arg0);
    if (D_80049F30(p) != 0) {
        return 0;
    }
    p->unk46 = 1;
    p->unk14 = func_8003E784;
    p->unk20 = arg1;
    p->unk18 = func_8003E7AC;
    return 1;
}
