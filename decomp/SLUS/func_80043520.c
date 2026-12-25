/* strncpy - Sony library function (LIBC2). */
typedef int s32; typedef unsigned char u8;

u8 *strncpy(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *ret = 0;
    u8 *p;
    s32 i;

    if (arg0) {
        i = 0;
        if (arg1) {
            p = arg0;
            if (arg2 > 0) {
                do {
                    if ((*arg0++ = *arg1++) == 0) {
                        i++;
                        while (i < arg2) {
                            *arg0++ = 0;
                            i++;
                        }
                        return p;
                    }
                    i++;
                } while (i < arg2);
            }
            ret = p;
        }
    }
    return ret;
}
