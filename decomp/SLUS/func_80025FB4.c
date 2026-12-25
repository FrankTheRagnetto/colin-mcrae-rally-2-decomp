/* cd_init_drive - Starts the CD drive at power-on, clears the two disc callbacks and waits a moment. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
void CdInit_v4(void);
void CdReadCallback(s32);
void CdSyncCallback(s32);

void cd_init_drive(void) {
    s32 i;

    CdInit_v4();
    CdReadCallback(0);
    CdSyncCallback(0);
    for (i = 0; i < 0xFFFF; i++) {
    }
}
