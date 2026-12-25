/* cd_on_seek_done - Runs by itself when the drive answers the positioning order: if all went well it starts the real reading, otherwise it restarts the drive and begins again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_80049A64;
extern volatile u8 D_80049A70;
extern s32 D_80054A74;
extern s32 D_80054B4C;
extern s32 D_80054B50;
extern s32 D_80054B54;
void cd_on_read_finished();
void CdSyncCallback(s32);
u8 cd_read_sectors(s32);
void CdReadCallback(void (*)());
void sys_copy_memory(void *, void *, s32);
void CdInit_v4(void);
void cd_start_read(s32, s32);
void cd_on_seek_done(u8 arg0) {
    s32 i;
    if (D_80049A70 != 0) {
        if (arg0 == 2) {
            D_80049A70 = 0;
            CdSyncCallback(0);
            if (cd_read_sectors(D_80054B50) && D_80049A64 != 0) {
                CdReadCallback(cd_on_read_finished);
            }
        } else {
            sys_copy_memory(&D_80054B54, &D_80054B4C, 4);
            CdInit_v4();
            CdReadCallback(0);
            CdSyncCallback(0);
            for (i = 0; i < 0xFFFF; i++) {
            }
            cd_start_read(D_80054A74, D_80054B50);
        }
    }
}
