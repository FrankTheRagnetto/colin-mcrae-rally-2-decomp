/* sprintf - Sony library function (LIBC2). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct {
    u32 left : 1, plus : 1, alt : 1, zero : 1, prec : 1, h : 1, l : 1, L : 1;
    s8 sign;
    s32 width, precision;
} Spec;
extern Spec D_80049A74;
extern u8 D_80048420[];
extern u8 D_80048434[];
s32 strlen(s8 *);
void *memchr(s8 *, u8, s32);
void memmove(s8 *, s8 *, s32);
#define ARG(t) (*(*(t **)&ap)++)

s32 sprintf(s8 *buf, s8 *fmt, ...) {
    s8 tmp[512];
    Spec spec;
    s8 *ap;
    s32 c;
    s8 *s;
    s8 *e;
    u8 *digits;
    u32 n;
    s32 len;
    s32 out;

    out = 0;
    ap = (s8 *)&fmt + 4;
    for (c = *fmt; c != 0; c = *++fmt) {
        if (c != '%') {
            buf[out++] = c;
            continue;
        }
        spec = D_80049A74;
        while (1) {
            c = *++fmt;
            if (c == '-') {
                spec.left = 1;
            } else if (c == '+') {
                spec.plus = 1;
            } else if (c == ' ') {
                spec.sign = c;
            } else if (c == '#') {
                spec.alt = 1;
            } else if (c == '0') {
                spec.zero = 1;
            } else {
                break;
            }
        }
        if (c == '*') {
            spec.width = ARG(s32);
            if (spec.width < 0) {
                spec.width = -spec.width;
                spec.left = 1;
            }
            c = *++fmt;
        } else {
            while (c >= '0' && c <= '9') {
                spec.width = spec.width * 10 + (c - '0');
                c = *++fmt;
            }
        }
        if (c == '.') {
            c = *++fmt;
            if (c == '*') {
                spec.precision = ARG(s32);
                c = *++fmt;
            } else {
                while (c >= '0' && c <= '9') {
                    spec.precision = spec.precision * 10 + (c - '0');
                    c = *++fmt;
                }
            }
            if (spec.precision >= 0) {
                spec.prec = 1;
            }
        }
        s = tmp + 512;
        if (spec.left) {
            spec.zero = 0;
        }
    again:
        switch (c) {
        case 'h':
            spec.h = 1;
            c = *++fmt;
            goto again;
        case 'l':
            spec.l = 1;
            c = *++fmt;
            goto again;
        case 'L':
            spec.L = 1;
            c = *++fmt;
            goto again;
        case 'd':
        case 'i':
            n = spec.l ? ARG(s32) : ARG(s32);
            if (spec.h) {
                n = (s16)n;
            }
            if ((s32)n < 0) {
                n = -n;
                spec.sign = '-';
            } else if (spec.plus) {
                spec.sign = '+';
            }
            goto dec;
        case 'u':
            n = spec.l ? ARG(u32) : ARG(u32);
            if (spec.h) {
                n = (u16)n;
            }
            spec.sign = 0;
        dec:
            if (!spec.prec) {
                if (spec.zero) {
                    spec.precision = spec.width;
                    if (spec.sign) {
                        spec.precision--;
                    }
                }
                if (spec.precision < 1) {
                    spec.precision = 1;
                }
            }
            for (len = 0; n != 0; n /= 10, len++) {
                *--s = n % 10 + '0';
            }
            while (len < spec.precision) {
                *--s = '0';
                len++;
            }
            if (spec.sign) {
                *--s = spec.sign;
                len++;
            }
            break;
        case 'o':
            n = spec.l ? ARG(u32) : ARG(u32);
            if (spec.h) {
                n = (u16)n;
            }
            if (!spec.prec) {
                if (spec.zero) {
                    spec.precision = spec.width;
                }
                if (spec.precision < 1) {
                    spec.precision = 1;
                }
            }
            for (len = 0; n != 0; n >>= 3, len++) {
                *--s = (n & 7) + '0';
            }
            if (spec.alt && len != 0 && *s != '0') {
                *--s = '0';
                len++;
            }
            while (len < spec.precision) {
                *--s = '0';
                len++;
            }
            break;
        case 'p':
            spec.precision = 8;
            spec.prec = 1;
            spec.l = 1;
        case 'X':
            digits = D_80048420;
            goto hex;
        case 'x':
            digits = D_80048434;
        hex:
            n = spec.l ? ARG(u32) : ARG(u32);
            if (spec.h) {
                n = (u16)n;
            }
            if (!spec.prec) {
                if (spec.zero) {
                    spec.precision = spec.width;
                    if (spec.alt) {
                        spec.precision -= 2;
                    }
                }
                if (spec.precision < 1) {
                    spec.precision = 1;
                }
            }
            for (len = 0; n != 0; n >>= 4, len++) {
                *--s = digits[n & 0xF];
            }
            while (len < spec.precision) {
                *--s = '0';
                len++;
            }
            if (spec.alt) {
                *--s = c;
                *--s = '0';
                len += 2;
            }
            break;
        case 'c':
            *--s = ARG(s32);
            len = 1;
            break;
        case 's':
            s = ARG(s8 *);
            if (spec.alt) {
                len = *(u8 *)s++;
                if (spec.prec && spec.precision < len) {
                    len = spec.precision;
                }
            } else if (!spec.prec) {
                len = strlen(s);
            } else {
                e = memchr(s, 0, spec.precision);
                if (e) {
                    len = e - s;
                } else {
                    len = spec.precision;
                }
            }
            break;
        case 'n':
            s = ARG(s8 *);
            if (spec.h) { *(s16 *)s = out; } else if (spec.l) { *(s32 *)s = out; } else { *(s32 *)s = out; }
            continue;
        default:
            if (c != '%') {
                goto done;
            }
            buf[out++] = c;
            continue;
        }
        if (len < spec.width && !spec.left) {
            do {
                buf[out++] = ' ';
                spec.width--;
            } while (len < spec.width);
        }
        memmove(buf + out, s, len);
        out += len;
        while (len < spec.width) {
            buf[out++] = ' ';
            len++;
        }
    }
done:
    buf[out] = 0;
    return out;
}
