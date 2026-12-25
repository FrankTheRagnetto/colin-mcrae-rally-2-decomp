/* snd_is_playing - Tells whether a sound started earlier is still in use. */
typedef int s32; typedef unsigned int u32; typedef unsigned char u8;
typedef struct { u8 pad[7]; u8 state; s32 x; s32 id; } T;
extern T D_80054D44[];

static inline s32 find(s32 id) {
    u32 k = id & 0x1F;
    s32 r = -1;

    if (k < 0x18) {
        if (id == D_80054D44[k].id) {
            r = k;
        }
    }
    return r;
}

s32 snd_is_playing(s32 arg0) {
    arg0 = find(arg0);
    if (arg0 != -1 && D_80054D44[arg0].state != 1) {
        return 1;
    }
    return 0;
}
