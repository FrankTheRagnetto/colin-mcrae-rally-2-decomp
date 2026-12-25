/* cd_poll_file_load - Moves the current file load forward and says whether it is still going on; if the disc gives an error it resets the drive and starts the file again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern u8 D_80049A64;
extern s32 D_80049A68;
extern volatile u8 D_80049A70;
extern s32 D_80054A74;
extern u8 D_80054B4C[];
extern s32 D_80054B50;
extern u8 D_80054B54[];
void CdInit_v4(void);
s32 CdControlF_v4(s32, void *);
s32 CdReadSync_v5(s32, s32);
void sys_copy_memory(void *, void *, s32);
void CdReadCallback(void (*)(void));
void CdSyncCallback(void (*)(void));
void cd_on_seek_done(void);
void cd_on_read_finished(s32, s32);
u8 cd_poll_seek(void);

static inline void start(s32 arg0, s32 arg1) {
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

s32 cd_poll_file_load(void) {
    s32 r;
    s32 i;

    if (D_80049A68 != 5 && !cd_poll_seek()) {
        r = CdReadSync_v5(1, 0);
        if (r < 0) {
            sys_copy_memory(D_80054B54, D_80054B4C, 4);
            CdInit_v4();
            CdReadCallback(0);
            CdSyncCallback(0);
            for (i = 0; i < 0xFFFF; i++) {}
            start(D_80054A74, D_80054B50);
            return 1;
        }
        if (r == 0) {
            cd_on_read_finished(2, 0);
            return 0;
        }
        return 1;
    }
    return D_80049A68 != 5;
}

