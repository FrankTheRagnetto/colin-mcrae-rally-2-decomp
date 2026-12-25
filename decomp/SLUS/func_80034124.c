/* sys_run_cleanups - Runs the registered clean-up jobs from the newest to the oldest until only the asked number is left, undoing whatever was set up after that point. */
typedef int s32;
extern s32 D_80049ECC;
extern void (*D_800584F8[])(void);

void sys_run_cleanups(s32 arg0) {
    while (arg0 < D_80049ECC--) {
        D_800584F8[D_80049ECC]();
    }
    D_80049ECC = arg0;
}
