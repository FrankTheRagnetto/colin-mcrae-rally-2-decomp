/* sony_mdec_reset - Sony library internals: resets the console's film-unpacking chip and, on a full reset, loads its standard tables again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern char D_8005AED8[];
extern s32 D_8005CF0C[];
extern s32 D_8005CF90[];
extern volatile s32 *D_8005D024;
extern volatile s32 *D_8005D030;
extern volatile s32 *D_8005D050;
void sony_mdec_send_data(s32 *, s32);
void sys_discard_debug_print(char *, s32);
void sony_mdec_reset(s32 arg0) {
    switch (arg0) {
    case 0:
        *D_8005D050 = 0x80000000;
        *D_8005D024 = 0;
        *D_8005D030 = 0;
        *D_8005D050 = 0x60000000;
        sony_mdec_send_data(D_8005CF0C, 0x20);
        sony_mdec_send_data(D_8005CF90, 0x20);
        break;
    case 1:
        *D_8005D050 = 0x80000000;
        *D_8005D024 = 0;
        *D_8005D030 = 0;
        *D_8005D030;
        *D_8005D050 = 0x60000000;
        break;
    default:
        sys_discard_debug_print(D_8005AED8, arg0);
        break;
    }
}
