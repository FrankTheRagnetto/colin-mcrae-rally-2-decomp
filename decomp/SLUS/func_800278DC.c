/* snd_install_bank - Takes a sound bank already read from disc, sends its samples to the sound chip and makes its sounds playable; up to four banks can be in use. */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u32 addr : 19; u32 rest : 13; } Smp;
typedef struct { s32 f0; u16 f4, n; Smp *smp; u8 *fC, *f10, *f14; s32 f18; u8 *data; s32 size; } Bank;
extern s32 D_80049A94;
extern Bank *D_80054D24[];
extern s32 D_80054D34[];
void sys_resize_memory(void *, s32);
void SpuSetTransferMode(s32);
s32 SpuSetTransferStartAddr(s32);
u32 SpuWrite(u8 *, u32);
s32 SpuMalloc(s32);
s32 SpuIsTransferCompleted(s32);

s32 snd_install_bank(u8 *arg0, u8 arg1) {
    Bank *b = (Bank *)arg0;
    u8 ok = 0;
    s32 i, a;

    if (arg0 != 0 && D_80049A94 < 4) {
        D_80054D24[D_80049A94] = b;
        D_80054D34[D_80049A94] = 0;
        D_80049A94++;
        b->smp = (Smp *)(arg0 + (s32)b->smp);
        b->fC = arg0 + (s32)b->fC;
        b->f10 = arg0 + (s32)b->f10;
        b->f14 = arg0 + (s32)b->f14;
        b->data = arg0 + (s32)b->data;
        a = SpuMalloc(b->size);
        if (a != -1) {
            D_80054D34[D_80049A94] = a;
            SpuSetTransferMode(0);
            SpuSetTransferStartAddr(a);
            SpuWrite(b->data, b->size);
            SpuIsTransferCompleted(1);
            for (i = 0; i < b->n; i++) {
                b->smp[i].addr += a;
            }
            ok = 1;
        }
        if (arg1) {
            sys_resize_memory(arg0, b->data - arg0);
        }
    }
    return ok;
}
