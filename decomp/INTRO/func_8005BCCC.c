/* DecDCTin - Sony library function (LIBPRESS). */
typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
void sony_mdec_send_data_intro();

void DecDCTin(u32 *arg0, s32 arg1) {
    if (arg1 & 1) {
        *arg0 &= 0xF7FFFFFF;
    } else {
        *arg0 |= 0x08000000;
    }
    if (arg1 & 2) {
        *arg0 |= 0x02000000;
    } else {
        *arg0 &= 0xFDFFFFFF;
    }
    sony_mdec_send_data_intro(arg0, *(u16 *)arg0);
}
