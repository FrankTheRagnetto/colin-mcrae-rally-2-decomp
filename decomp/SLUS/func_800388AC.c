/* func_800388AC -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 b0, b1, mode, cost, b4; } K;
typedef struct { u8 p0[4]; K *k; u8 p1[0x20]; u8 *buf; u8 p2[8]; u8 len; u8 p3[0x22]; u8 out[6]; u8 slot[6]; u8 p4[0xE6 - 0x63]; u16 st; u8 kind; u8 nk; } O;
extern s32 D_80049F5C;
u8 *bzero(u8 *, s32);

void func_800388AC(O *arg0) {
 #define LN *(volatile u8 *)&arg0->len

    s32 i, j, found, mask;
    s32 n; s16 k; s32 m;
    u8 *a, *b;

    bzero(arg0->out, 6);
    if (arg0->st != 0 && arg0->buf != NULL) {
        n = 6;
        if (LN < 7) n = arg0->len;
        i = 0; if (arg0->nk) { do {
            found = 0;
            mask = 1;
            if (arg0->k[i].mode != 0) mask = 0xFF;
            a = arg0->slot;
            b = arg0->buf;
            j = 0; if (n != 0) while (1) {
                if (*a == i && (*b & mask)) {
                    found = 1;
                    break;
                }
                a++; b++; j++; if (j >= n) break;
            }
            if (found) {
                s32 t = D_80049F5C + arg0->k[i].cost;
                if (t < 0x3D) D_80049F5C = t;
                else found = 0;
                if (found) {
                    a = arg0->slot;
                    b = arg0->out;
                    j = 0; if (n) do {
                        if (*a++ == i) *b = 1;
                        b++; j++;
                    } while (j < n);
                }
            }
            i++; } while (i < arg0->nk);
        }
    } else if ((k = arg0->kind, k == 4 || k == 5 || k == 7) && arg0->st == 0 && arg0->len >= 2) {
        if ((arg0->buf[0] & 0xC0) == 0x40 && (arg0->buf[1] & 1) && D_80049F5C + 10 < 0x3D) {
            arg0->out[1] = 1;
            arg0->out[0] = 1;
            D_80049F5C += 10;
        }
    } else if (arg0->kind == 3) {
        arg0->out[0] = 1;
    } else if (arg0->st == 0) {
        for (j = 0; j < 6; j++) arg0->out[j] = 1;
    }
}
