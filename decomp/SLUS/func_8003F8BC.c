/* bzero - Sony library function (LIBC2). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
u8 *bzero(u8 *p, s32 n) { u8 *r = 0; if (p) { r = p; if (n <= 0) r = 0; else do { *p++ = 0; n--; } while (n > 0); } return r; }
