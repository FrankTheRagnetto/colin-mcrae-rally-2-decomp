/* MemCardClose - Sony library function (LIBMCRD). */
typedef int s32;
void close(s32);
extern s32 D_8005A8E0;

void MemCardClose(void) {
    s32 *fd = &D_8005A8E0;

    if (*fd >= 0) {
        close(*fd);
        *fd = -1;
    }
}
