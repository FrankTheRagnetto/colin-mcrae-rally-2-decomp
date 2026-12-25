/* strcat - Sony library function (LIBC2). */
typedef int s32; typedef signed char s8;
s32 strlen(s8 *);

s8 *strcat(s8 *arg0, s8 *arg1) {
    s8 *start;

    if (arg0 == 0 || arg1 == 0) {
        return 0;
    }
    if (arg0 + strlen(arg0) != arg1 + strlen(arg1)) {
        start = arg0;
        while (*arg0++) {
        }
        arg0--;
        while ((*arg0++ = *arg1++)) {
        }
        return start;
    }
    return 0;
}
