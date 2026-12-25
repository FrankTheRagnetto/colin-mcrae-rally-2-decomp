/* sony_mdec_send_data_intro - Sends a block of compressed picture data to the console's video unpacking chip. */
typedef int s32; typedef unsigned int u32;
extern s32 *D_8005C2E8;
extern s32 *D_8005C2EC;
extern s32 *D_8005C2F0;
extern s32 *D_8005C318;
extern s32 *D_8005C320;
s32 sony_mdec_wait_input_intro();

void sony_mdec_send_data_intro(s32 *arg0, u32 arg1) {
    sony_mdec_wait_input_intro();
    *D_8005C320 |= 0x88;
    *D_8005C2E8 = (s32)(arg0 + 1);
    *D_8005C2EC = ((arg1 >> 5) << 0x10) | 0x20;
    *D_8005C318 = *arg0;
    *D_8005C2F0 = 0x01000201;
}
