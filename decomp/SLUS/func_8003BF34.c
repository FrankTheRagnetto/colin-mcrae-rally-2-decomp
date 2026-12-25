/* _putchar - Sony library function (LIBC2). */
typedef int s32;
void write(s32, char *, s32);
extern s32 D_8004B288;
extern s32 D_8004B28C;
extern signed char D_8004B921[];
extern signed char D_8005A084[];

void _putchar(signed char c) {
    switch (c) {
    case '\n':
        _putchar('\r');
        D_8004B288 = 0;
        break;
    case '\t':
        do {
            _putchar(' ');
        } while (D_8004B288 & 7);
        return;
    default:
        if (D_8004B921[(unsigned char)c] & 0x97)
            D_8004B288++;
        break;
    }
    if (D_8004B28C >= 0x20) {
        write(1, D_8005A084, D_8004B28C);
        D_8004B28C = 0;
    }
    { s32 *p = &D_8004B28C; s32 n = *p; D_8005A084[n] = c; *p = n + 1; }
}
