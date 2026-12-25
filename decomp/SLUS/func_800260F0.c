/* cd_start_read - Begins loading the current disc file into memory in the background: notes how much and where, and sends the drive to the right spot, restarting it until it obeys. */
typedef int s32; typedef unsigned char u8; typedef signed char s8;
extern u8 D_80049A64;
extern s32 D_80049A68;
extern s8 D_80049A70;
extern s32 D_80054A74;
extern u8 D_80054B4C[];
extern s32 D_80054B50;
extern u8 D_80054B54[];
void cd_on_seek_done();
s32 CdControlF_v4();
void CdInit_v4();
void CdReadCallback();
void CdSyncCallback();
void sys_copy_memory();

void cd_start_read(s32 arg0, s32 arg1) {
    s32 i;

    if (D_80049A68 == 5) {
        D_80049A68 = 2;
    }
    D_80054A74 = arg0;
    D_80054B50 = arg1;
    sys_copy_memory(D_80054B4C, D_80054B54, 4);
    D_80049A70 = 1;
    while (CdControlF_v4(2, D_80054B54) == 0) {
        CdInit_v4();
        CdReadCallback(0);
        CdSyncCallback(0);
        for (i = 0; i < 0xFFFF; i++) {
        }
    }
    if (D_80049A64 != 0) {
        CdSyncCallback(cd_on_seek_done);
    }
}
