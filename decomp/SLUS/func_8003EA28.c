/* strncat - Sony library function (LIBC2). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
s8 *strncat(s8 *s1, s8 *s2, s32 n) {
    s8 *save;
    if (s1 == NULL || s2 == NULL) return NULL;
    save = s1;
    while (*s1++) ;
    s1--;
    while ((*s1++ = *s2++) != 0) {
        if (--n < 0) { s1[-1] = 0; break; }
    }
    return save;
}

