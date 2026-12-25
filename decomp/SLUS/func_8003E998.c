/* strncmp - Sony library function (LIBC2). */
typedef signed char s8; typedef int s32;

s32 strncmp(s8 *a, s8 *b, s32 n) {
    if (a == 0 || b == 0) {
        s32 r = 0;
        if (a != b) {
            r = -1;
            if (a != 0) {
                r = 1;
            }
        }
        return r;
    }
    while (--n >= 0 && *a == *b++) {
        if (*a++ == 0) {
            return 0;
        }
    }
    if (n < 0) {
        return 0;
    }
    return *a - b[-1];
}
