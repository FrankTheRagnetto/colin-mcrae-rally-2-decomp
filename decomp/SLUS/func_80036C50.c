/* func_80036C50 -  (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[0x3C]; u8 *f3C; } P;
extern s32 D_80049F58;
extern s32 (*D_80049F9C[])(P *);
extern void (*D_80049F14)(s32);
s32 _padClrIntSio0(void);
void _padSetRC2wait(s32);

void func_80036C50(P *arg0) {
    s32 r;s32 *p = &D_80049F58;s32 (*f)(P *);

    f = D_80049F9C[*p]; ++*p; r = f(arg0);
    if (r >= 0) {
        if (D_80049F58 != 0 && (D_80049F58 != 3 || *arg0->f3C != 0x80)) {
            _padSetRC2wait(0x3C);
            if (_padClrIntSio0() == 0) {
                D_80049F14(-3);
            }
        }
        if (D_80049F58 >= 5) {
            D_80049F58--;
        }
    } else {
        D_80049F14(r);
    }
}
