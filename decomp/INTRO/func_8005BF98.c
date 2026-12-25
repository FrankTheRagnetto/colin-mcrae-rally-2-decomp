/* sony_mdec_wait_input_intro - Waits until the video unpacking chip has taken all the compressed data, giving up and resetting it if it takes too long. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern u8 D_8005AE64[];
extern volatile s32 *D_8005C31C;
void sony_mdec_timeout_reset_intro(void *);

s32 sony_mdec_wait_input_intro(void) {
    volatile s32 t = 0x100000;

    while (*D_8005C31C & 0x20000000) {
        if (--t == -1) {
            sony_mdec_timeout_reset_intro(D_8005AE64);
            return -1;
        }
    }
    return 0;
}

