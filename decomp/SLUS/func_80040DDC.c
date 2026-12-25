/* func_80040DDC -  (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
extern void (*D_8004B428)(u8, u8 *);
extern void (*D_8004B42C)(u8, u8 *);
extern volatile u8 *D_8004B6EC;
extern volatile u8 D_8004B705;
extern u8 D_8005A844[];
extern u8 D_8005A84C[];
int func_8003FA0C();

void func_80040DDC(void) {
    s32 intr;
    u8 idx;
    volatile u8 *p = &D_8004B705;
    volatile u8 *q = p - 1;

    idx = *D_8004B6EC & 3;
    while ((intr = func_8003FA0C()) != 0) {
        if (intr & 4) {
            if (D_8004B42C != 0) {
                D_8004B42C(*p, D_8005A84C);
            }
        }
        if (intr & 2) {
            if (D_8004B428 != 0) {
                D_8004B428(*q, D_8005A844);
            }
        }
    }
    *D_8004B6EC = idx;
}
