/* puts - Sony library function (LIBC2). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s8 D_80048830[];
void _putchar(s8);
void _putchar_flash(void);
void puts(s8 *arg0) {
    s8 c;
    if (arg0 == 0) {
        arg0 = D_80048830;
    }
    while ((c = *arg0++) != 0) {
        _putchar(c);
    }
    _putchar_flash();
}
