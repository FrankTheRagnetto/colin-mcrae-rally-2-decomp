/* strlen - Sony library function (LIBC2). */
typedef int s32; typedef signed char s8;

s32 strlen(s8 *arg0) {
    s32 n = 0;
    s32 ret = 0;

    if (arg0 != 0) {
        while (*arg0++ != 0) {
            n++;
        }
        ret = n;
    }
    return ret;
}
