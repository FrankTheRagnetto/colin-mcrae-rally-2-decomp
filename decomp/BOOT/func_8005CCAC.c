/* sony_mdec_wait_input - Sony library internals: waits until the film-unpacking chip has taken all its data, and resets it if that takes too long. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern u8 D_8005AEF4[];
extern volatile s32 *D_8005D050;
void sony_mdec_timeout_reset(void *);

s32 sony_mdec_wait_input(void) {
    volatile s32 t = 0x100000;

    while (*D_8005D050 & 0x20000000) {
        if (--t == -1) {
            sony_mdec_timeout_reset(D_8005AEF4);
            return -1;
        }
    }
    return 0;
}

