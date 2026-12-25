/* text_get_string - Gives the text with a certain number in the current language, or «INVALID TEXT STRING» if the number is too high. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_80048958[]; extern u8 **D_80049EBC; extern s32 D_80049EC4; extern s32 D_80049EC8;
u8 *text_get_string(s32 i) { if (i < D_80049EC8) { return D_80049EBC[D_80049EC4 + i]; } return D_80048958; }
