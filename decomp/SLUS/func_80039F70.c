/* strchr - Sony library function (LIBC2). */
typedef signed char s8;

s8 *strchr(s8 *s, s8 ch) {
    s8 c;

    if (s != 0) {
        do {
            c = *s;
            if (c == ch) {
                goto found;
            }
            s++;
        } while (c != 0);
    }
    return 0;
found:
    return s;
}
