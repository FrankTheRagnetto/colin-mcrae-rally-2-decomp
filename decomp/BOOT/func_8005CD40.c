/* sony_mdec_wait_output - Sony library internals: waits until the film-unpacking chip has delivered its picture data, and resets it if that takes too long. */
typedef int s32; typedef unsigned char u8;
extern u8 D_8005AF04[];
extern volatile s32 *D_8005D030;
void sony_mdec_timeout_reset(u8 *);

s32 sony_mdec_wait_output(void) {
    volatile s32 timeout = 0x100000;

    while (*D_8005D030 & 0x1000000) {
        if (--timeout == -1) {
            sony_mdec_timeout_reset(D_8005AF04);
            return -1;
        }
    }
    return 0;
}
