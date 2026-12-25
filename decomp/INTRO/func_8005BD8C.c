/* sony_mdec_reset_intro - Resets the console's video unpacking chip, and on a full reset also reloads its standard picture-quality and conversion tables. */
typedef unsigned char u8; typedef int s32;
extern u8 D_8005AE48[];
extern u8 D_8005C1D8[];
extern u8 D_8005C25C[];
extern volatile s32 *D_8005C2F0;
extern volatile s32 *D_8005C2FC;
extern volatile s32 *D_8005C31C;
void sys_discard_debug_print(u8 *, s32);
void sony_mdec_send_data_intro(u8 *, s32);

void sony_mdec_reset_intro(s32 arg0) {
    switch (arg0) {
    case 0:
        *D_8005C31C = 0x80000000;
        *D_8005C2F0 = 0;
        *D_8005C2FC = 0;
        *D_8005C31C = 0x60000000;
        sony_mdec_send_data_intro(D_8005C1D8, 0x20);
        sony_mdec_send_data_intro(D_8005C25C, 0x20);
        break;
    case 1:
        *D_8005C31C = 0x80000000;
        *D_8005C2F0 = 0;
        *D_8005C2FC = 0;
        *D_8005C2FC;
        *D_8005C31C = 0x60000000;
        break;
    default:
        sys_discard_debug_print(D_8005AE48, arg0);
        break;
    }
}
