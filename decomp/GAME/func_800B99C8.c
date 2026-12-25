/* replay_load_recording - Loads a recording from a file and throws it away if its size does not match what its header promises. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 pad[0x28]; s16 n; s16 m; u8 pad2[0x10]; } H;
extern u8 D_800D7248;
void replay_free_all_recordings(void);
void sys_register_cleanup(void (*)(void), s32);
void *cd_load_file(s32);
s32 cd_get_loaded_size(void);
void replay_link_recording(H *, s32);
void sys_free_memory(void *);

H *replay_load_recording(s32 arg0) {
    H *h = NULL;
    void *p;
    s32 size, a, b;

    if (D_800D7248 == 0) {
        sys_register_cleanup(replay_free_all_recordings, 0);
        D_800D7248 = 1;
    }
    p = cd_load_file(arg0);
    if (p != NULL) {
        h = p;
        size = cd_get_loaded_size();
        a = 0x3C + h->n * 0x27FC + h->n * h->m * 4 + h->n * 2;
        b = 0x3C + h->n * 0x5C + h->n * h->m * 4 + h->n * 2;
        if (size != a && size != b) {
            h = NULL;
            sys_free_memory(p);
        } else {
            replay_link_recording(h, 1);
        }
    }
    return h;
}

