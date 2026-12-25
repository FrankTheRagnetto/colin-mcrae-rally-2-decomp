/* _padIsVsync - Sony library function (LIBPAD). */
typedef int s32;
extern void (*D_80049F3C)(void);
extern s32 *D_80049F88;

s32 _padIsVsync(void) {
    if (!(D_80049F88[1] & 1)) return 0;
    if (!(D_80049F88[0] & 1)) return 0;
    if (D_80049F3C != 0) {
        D_80049F3C();
    }
    return 1;
}
