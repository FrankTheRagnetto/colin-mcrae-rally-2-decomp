/* cd_wait_file_load - Waits, doing nothing else, until the current file load is finished. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
u8 cd_poll_file_load(void);

void cd_wait_file_load(void) {
    s32 i;

    while (cd_poll_file_load()) {
        for (i = 0; i < 1000; i++) {
        }
    }
}
