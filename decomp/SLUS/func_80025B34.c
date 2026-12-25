/* cd_start_file_load - Finds a file on the disc and starts reading it to a given place in memory without waiting for the end; it gives back the size of the file. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { u8 pos[4]; s32 size; u8 name[16]; } CdFile;
extern u8 D_80049A64;
extern volatile s32 D_80049A68;
extern s8 D_80049A70;
extern s32 D_80054A74;
extern u8 D_80054B4C[];
extern s32 D_80054B50;
extern CdFile D_80054B54;
extern s32 D_80054B58;
void CdInit_v4(void);
s32 CdControlF_v4(s32, void *);
void sys_copy_memory(void *, void *, s32);
void cd_find_file(s32, CdFile *);
void cd_on_seek_done(void);
void CdReadCallback(void (*)(void));
void CdSyncCallback(void (*)(void));
void snd_stop_music(void);

static inline void find(s32 arg0, CdFile *arg1) {
    if (arg0 == 0) {
        D_80054B54 = *arg1;
    } else {
        cd_find_file(arg0, &D_80054B54);
    }
}

static inline void start(s32 arg0, s32 arg1) {
    s32 i;

    if (D_80049A68 == 5) {
        D_80049A68 = 2;
    }
    D_80054A74 = arg0;
    D_80054B50 = arg1;
    sys_copy_memory(D_80054B4C, &D_80054B54, 4);
    D_80049A70 = 1;
    while (CdControlF_v4(2, &D_80054B54) == 0) {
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

s32 cd_start_file_load(s32 arg0, s32 arg1) {
    snd_stop_music();
    find(arg0, 0);
    if (D_80054B54.size == 0) {
        return 0;
    }
    D_80049A68 = 2;
    start(D_80054B54.size, arg1);
    return D_80054B58;
}
