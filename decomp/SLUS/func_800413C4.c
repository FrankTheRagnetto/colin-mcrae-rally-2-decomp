/* _spu_t - Sony library function (LIBSPU). */
typedef unsigned char u8; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x1A6]; volatile u16 addr; u16 p1A8; volatile u16 ctrl; } Spu;
extern Spu *D_8004B730;
extern volatile u32 *D_8004B734;
extern volatile u32 *D_8004B738;
extern volatile u32 *D_8004B73C;
extern u16 D_8004B748;
extern s32 D_8004B758;
extern s32 D_8004B780;
extern u32 D_8004B784;
extern u32 D_8004B788;
void func_80041808(void);
void func_80041830(void);
#define ARG(t) (ap += 4, *(t *)(ap - 4))

s32 _spu_t(s32 mode, ...) {
    char *ap;
    u32 n, size;
    u16 want;
    u32 chcr;

    ap = (char *)&mode + 4;
    switch (mode) {
    case 2:
        size = ARG(u32);
        D_8004B748 = size >> D_8004B758;
        D_8004B730->addr = D_8004B748;
        break;
    case 1:
        D_8004B780 = 0;
        n = 0;
        while (D_8004B730->addr != D_8004B748) {
            if (++n > 0xF00) return -2;
        }
        D_8004B730->ctrl = (D_8004B730->ctrl & ~0x30) | 0x20;
        break;
    case 0:
        D_8004B780 = 1;
        n = 0;
        while (D_8004B730->addr != D_8004B748) {
            if (++n > 0xF00) return -2;
        }
        D_8004B730->ctrl |= 0x30;
        break;
    case 3:
        want = 0x20;
        if (D_8004B780 == 1) want = 0x30;
        n = 0;
        while ((D_8004B730->ctrl & 0x30) != want) {
            if (++n > 0xF00) return -2;
        }
        if (D_8004B780 == 1) func_80041830();
        else func_80041808();
        size = ARG(u32);
        D_8004B784 = size;
        size = ARG(u32);
        D_8004B788 = (size >> 6) + ((size & 0x3F) != 0);
        *D_8004B734 = D_8004B784;
        *D_8004B738 = (D_8004B788 << 16) | 0x10;
        chcr = 0x01000201;
        if (D_8004B780 == 1) chcr = 0x01000200;
        *D_8004B73C = chcr;
        break;
    }
    return 0;
}
