/* snd_get_effect_volume - Tells the current loudness of one sound that is playing, or 0 if that sound is gone. */
typedef int s32; typedef unsigned int u32;
typedef struct { s32 v; s32 unk4; s32 unk8; s32 id; } E;
extern E D_80054D44[];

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

s32 snd_get_effect_volume(s32 arg0) {
    arg0 = find(arg0);
    if (arg0 != -1) {
        return D_80054D44[arg0].v;
    }
    return 0;
}
