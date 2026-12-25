/* func_8003C0C4 -  (a best reading, not sure) */
typedef int s32;
extern void (*D_8004B298)(void);
extern s32 D_8004B2B8;

void func_8003C0C4(void) {
    void (**p)(void);
    s32 i;

    i = 0;
    p = &D_8004B298;
    D_8004B2B8 += 1;
    do {
        if (*p != 0) {
            (*p)();
        }
        i += 1;
        p += 1;
    } while (i < 8);
}
