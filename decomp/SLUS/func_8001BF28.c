/* loading_get_fonts_folder - Gives the name of the disc folder that holds the race lettering, which is the main folder. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s8 c[6]; } C6;
extern const C6 D_800481C0;
extern C6 D_8004C604;
C6 *loading_get_fonts_folder(void) {
    D_8004C604 = D_800481C0;
    return &D_8004C604;
}
