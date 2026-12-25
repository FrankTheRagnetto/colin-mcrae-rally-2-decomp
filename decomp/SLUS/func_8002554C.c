/* cd_on_read_finished - Called by itself when a disc read ends: marks the file as loaded and calls whoever was waiting; if the read failed it resets the drive and starts the file again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern volatile s32 D_80049A68;
extern void (*D_80049A6C)(void);
extern s32 D_80054A74;
extern s32 D_80054B4C;
extern s32 D_80054B50;
extern s32 D_80054B54;
s32 CdPosToInt(void *);
s32 VSync_v3(s32);
s32 rand(void);
void srand(s32);
void CdIntToPos(s32, void *);
void CdSyncCallback(s32);
void CdReadCallback(void (*)());
void sys_copy_memory(void *, void *, s32);
void CdInit_v4(void);
void cd_start_read(s32, s32);
void cd_on_read_finished(u8 arg0) {
    s32 a;
    s32 b;
    s32 i;
    if (D_80049A68 != 5) {
        if (arg0 == 2) {
            CdReadCallback(0);
            CdIntToPos(CdPosToInt(&D_80054B54) + ((u32) (D_80054A74 + 0x7FF) >> 0xB), &D_80054B54);
            a = rand();
            b = VSync_v3(1);
            srand(a ^ b ^ VSync_v3(-1));
            D_80049A68 = 5;
            if (D_80049A6C != 0) {
                D_80049A6C();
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
