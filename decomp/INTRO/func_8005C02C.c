/* sony_mdec_wait_output_intro - Waits until the unpacked picture data has all arrived in memory, giving up and resetting the chip if it takes too long. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern u8 D_8005AE74[];
extern volatile s32 *D_8005C2FC;
void sony_mdec_timeout_reset_intro(void *);

s32 sony_mdec_wait_output_intro(void) {
    volatile s32 t = 0x100000;

    while (*D_8005C2FC & 0x01000000) {
        if (--t == -1) {
            sony_mdec_timeout_reset_intro(D_8005AE74);
            return -1;
        }
    }
    return 0;
}

