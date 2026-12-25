/* sys_discard_debug_print - Stands in for the message printing used by the programmers: it takes the text and throws it away, so the finished game prints nothing there. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
s32 sys_discard_debug_print(char *fmt, ...) { return 0; }
