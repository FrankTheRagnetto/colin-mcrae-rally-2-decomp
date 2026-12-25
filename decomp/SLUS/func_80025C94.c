/* cd_start_file_load_alloc - Finds a file, reserves enough memory for it, rounded up to whole disc blocks, and starts reading it there; it gives back where the file will be. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
typedef struct { s32 pos; s32 size; u8 name[16]; } File;
extern s32 D_80049A68;
extern s32 D_80054A78;
extern File D_80054B54; extern s32 D_80054B58;
s32 VSync_v3(s32);
void cd_start_file_load(s32, void *);
void cd_wait_file_load(void);
void cd_find_file(s32, File *);
void *sys_alloc_memory(s32);
s32 rand(void);
void srand(s32);
void snd_stop_music(void);

static __inline__ File *Nul(void) { return (File *)0; }
void *cd_start_file_load_alloc(File *arg0) {
    s32 n;
s32 k;
    void *p;
    snd_stop_music();
    k = arg0 != 0; if (!k) { D_80054B54 = *(File *)0; } else { cd_find_file((s32)arg0, &D_80054B54); }
    D_80054A78 = D_80054B58;
    n = ((u32)(D_80054B58 + 0x7FF) >> 11) << 11;
    if (n == 0) return 0;
    cd_wait_file_load();
    srand(rand() ^ VSync_v3(1) ^ VSync_v3(-1));
    D_80049A68 = 5;
    p = sys_alloc_memory(n);
    if (p == 0) return 0;
    cd_start_file_load((s32)arg0, p);
    return p;
}
