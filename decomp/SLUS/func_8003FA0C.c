/* func_8003FA0C -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern char D_80048C70[], D_80048C7C[], D_80048C98[], D_80048CAC[];
extern s32 D_8004B430, D_8004B434, D_8004B438, D_8004B43C;
extern u8 D_8004B445;
extern char *D_8004B44C[];
extern s32 D_8004B4EC[], D_8004B5EC[];
extern volatile u8 *D_8004B6EC, *D_8004B6F0, *D_8004B6F8, *D_8004B6FC;
extern volatile u8 D_8004B704[];
extern u8 D_8005A844[], D_8005A84C[], D_8005A854[];
int sys_discard_debug_print();
void puts();

static __inline__ void cpy(volatile u8 *d, volatile u8 *s, int n) {
    if (d != 0) {
        while (n--) *d++ = *s++;
    }
}

s32 func_8003FA0C(void) {
    volatile u8 bf;
    volatile u8 res[8];
    s32 i, j, stat;

    *D_8004B6EC = 1;
    bf = *D_8004B6F0 & 7;
    stat = 0;
    if (bf == 0) return 0;
    while (bf != (*D_8004B6F0 & 7)) bf = *D_8004B6F0 & 7;
    for (i = 0; i < 8; i++) {
        if (!(*D_8004B6EC & 0x20)) break;
        res[i] = *D_8004B6F8;
    }
    for (j = i; j < 8; j++) res[j] = 0;
    *D_8004B6EC = 1;
    *D_8004B6F0 = 7;
    *D_8004B6FC = 7;
    if (bf != 3 || D_8004B5EC[D_8004B445] != 0) {
        if (!(D_8004B434 & 0x10) && (res[0] & 0x10)) D_8004B43C++;
        D_8004B434 = res[0];
        D_8004B438 = res[1];
        stat = D_8004B434 & 0x1D;
    }
    if (bf == 5) {
        if (D_8004B430 >= 3) sys_discard_debug_print(D_80048C70);
        if (D_8004B430 >= 3) sys_discard_debug_print(D_80048C7C, D_8004B44C[D_8004B445], D_8004B434, D_8004B438);
    }
    switch (bf) {
    case 3:
        if (stat) {
            D_8004B704[0] = 5;
            cpy(D_8005A844, res, 8);
            return 2;
        }
        if (D_8004B4EC[D_8004B445]) {
            D_8004B704[0] = 3;
            cpy(D_8005A844, res, 8);
            return 1;
        }
        D_8004B704[0] = 2;
        cpy(D_8005A844, res, 8);
        return 2;
    case 2:
        D_8004B704[0] = stat ? 5 : 2;
        cpy(D_8005A844, res, 8);
        return 2;
    case 1: { volatile u8 *p = D_8004B704;
        if (stat && i == 1) stat = 0;
        p[1] = stat ? 5 : 1;
        cpy(D_8005A84C, res, 8);
        *D_8004B6EC = 0;
        *D_8004B6F0 = 0;
        return 4; }
    case 4: { volatile u8 *p = D_8004B704;
        p[1] = p[2] = 4;
        cpy(D_8005A854, res, 8);
        cpy(D_8005A84C, res, 8);
        return 4; }
    case 5: { volatile u8 *p = D_8004B704;
        p[0] = p[1] = 5;
        cpy(D_8005A844, res, 8);
        cpy(D_8005A84C, res, 8);
        return 6; }
    default:
        puts(D_80048C98);
        sys_discard_debug_print(D_80048CAC, bf);
        return 0;
    }
}
