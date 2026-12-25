/* memchr - Sony library function (LIBC2). */
typedef unsigned char u8; typedef int s32;

void *memchr(u8 *s, u8 c, s32 n) {
    if (s == 0 || n <= 0) {
        return 0;
    }
    while (--n >= 0) {
        if (*s++ == c) {
            return s - 1;
        }
    }
    return 0;
}
