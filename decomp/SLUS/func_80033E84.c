/* text_build_line_table - Cuts the loaded text file of each language into single lines and notes where each one starts, so any line can be fetched by its number. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern u8 **D_80049EBC;
extern s8 D_80049EC0;
extern s8 D_80049EC1;
extern s32 D_80049EC4;
extern s32 D_80049EC8;
s32 sys_alloc_memory(s32);

void text_build_line_table(s32 arg0, s32 arg1, u8 **arg2) {
    s32 i, j;
    u8 *p, *s;

    D_80049EC0 = 0;
    D_80049EC4 = 0;
    D_80049EC1 = arg0;
    D_80049EC8 = arg1;
    D_80049EBC = (u8 **)sys_alloc_memory(arg0 * arg1 * 4);
    if (D_80049EBC != NULL) {
        for (i = 0; i < arg0; i++) {
            s = arg2[i];
            for (j = 0; j < arg1; j++) {
                D_80049EBC[i * arg1 + j] = s;
                p = s;
                while (*p >= 0x20) p++;
                *p = 0;
                do {
                    p++;
                } while (*p < 0x20);
                s = p;
            }
        }
    }
}
