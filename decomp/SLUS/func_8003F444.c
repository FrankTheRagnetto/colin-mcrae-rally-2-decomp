/* save_count_free_blocks - Counts how many of the fifteen blocks of a memory card are still free. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 name[0x18]; s32 size; u8 p1C[0xC]; } DirEntry;
extern u8 D_80048AFC[];
extern DirEntry D_8005A3E4[];
void MemCardSync(s32, s32, s32);
s32 MemCardGetDirentry(s32, u8 *, DirEntry *, s32 *, s32, s32);

s32 save_count_free_blocks(s32 arg0) {
    s32 n;
    s32 used = 0;
    s32 i;
    s32 chan = ((arg0 & 1) << 4) | (arg0 >> 1);

    MemCardSync(0, 0, 0);
    if (MemCardGetDirentry(chan, D_80048AFC, D_8005A3E4, &n, 0, 0xF) == 0) {
        for (i = 0; i < n; i++) {
            used += D_8005A3E4[i].size / 8192;
        }
        return used < 0xF ? 0xF - used : 0;
    }
    return 0;
}
