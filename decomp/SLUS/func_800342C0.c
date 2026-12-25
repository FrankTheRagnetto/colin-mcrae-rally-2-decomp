/* strcpy - Sony library function (LIBC2). */
typedef unsigned char u8;

u8 *strcpy(u8 *dst, u8 *src) {
    u8 *start;

    if (dst == 0 || src == 0) {
        return 0;
    }
    start = dst;
    while ((*dst++ = *src++) != 0) {
    }
    return start;
}
