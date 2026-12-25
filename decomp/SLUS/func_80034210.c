/* strcmp - Sony library function (LIBC2). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
s32 strcmp(s8 *s1, s8 *s2) {
    u8 c; s32 a, b;
    if (s1 == NULL || s2 == NULL) {
        s32 r = 0;
        if (s1 != s2) {
            r = -1;
            if (s1 != 0) {
                r = 1;
            }
        }
        return r;
    }
    while (a = *s1, c = *(volatile u8 *)s1, a == *s2++) {
        s1++; if (c == 0) return 0;
    }
    return *s1 - *--s2;
}

