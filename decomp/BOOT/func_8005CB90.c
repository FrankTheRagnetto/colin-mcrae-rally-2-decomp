/* sony_mdec_send_data - Sony library internals: sends packed film data to the film-unpacking chip. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 *D_8005D01C;
extern s32 *D_8005D020;
extern s32 *D_8005D024;
extern s32 *D_8005D04C;
extern s32 *D_8005D054;
void sony_mdec_wait_input(void);

void sony_mdec_send_data(s32 *arg0, u32 arg1) {
    sony_mdec_wait_input();
    *D_8005D054 |= 0x88;
    *D_8005D01C = (s32)(arg0 + 1);
    *D_8005D020 = ((arg1 >> 5) << 0x10) | 0x20;
    *D_8005D04C = *arg0;
    *D_8005D024 = 0x01000201;
}
