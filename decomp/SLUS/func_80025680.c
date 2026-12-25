/* cd_poll_seek - Checks whether the disc drive has reached the start of the file; when it has, it starts the reading, and on an error it resets the drive and tries again. It answers yes while still waiting. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern volatile u8 D_80049A64;
extern s32 D_80049A68[];
extern volatile u8 D_80049A70[];
extern s32 D_80054A74[];
extern u8 D_80054B4C[];
extern s32 D_80054B50[];
extern u8 D_80054B54[];
void CdInit_v4(void);
s32 CdSync(s32, s32);
void sys_copy_memory(void *, void *, s32);
void CdReadCallback(void (*)(void));
void CdSyncCallback(s32);
void cd_start_read(s32, s32);
u8 cd_read_sectors(s32);
void cd_on_read_finished(void);

s32 cd_poll_seek(void) {
    s32 r;
    s32 i; s32 t;

    if (D_80049A70[0] != 0) {
        r = CdSync(1, 0);
        if (r == 5) {
            sys_copy_memory(D_80054B54, D_80054B4C, 4);
            CdInit_v4();
            CdReadCallback(NULL);
            CdSyncCallback(0);
            for (i = 0; i < 0xFFFF; i++) {}
            cd_start_read(D_80054A74[0], D_80054B50[0]);
            return 1;
        }
        if (D_80049A68[0] == 5) {
            return r != 2;
        }
        if (r != 2) return 1;
        if (D_80049A70[0] == 0) return 0;
        D_80049A70[0] = 0;
        CdSyncCallback(0);
        if (!cd_read_sectors(D_80054B50[0])) return 0;
        if (D_80049A64 == 0) return 0;
        CdReadCallback(cd_on_read_finished);
    }
     return 0;
}

