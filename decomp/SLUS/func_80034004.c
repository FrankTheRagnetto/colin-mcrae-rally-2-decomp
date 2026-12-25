/* text_select_language - Switches the texts to another of the languages already in memory; a language that is not there is ignored. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s8 D_80049EC0;
extern u8 D_80049EC1;
extern s32 D_80049EC4;
extern s32 D_80049EC8;
void text_select_language(s32 arg0) {
    if (arg0 < D_80049EC1) {
        D_80049EC0 = arg0;
        D_80049EC4 = arg0 * D_80049EC8;
    }
}
