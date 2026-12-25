/* snd_set_effect_volume - Changes the loudness of one sound already playing, sharing it between left and right when stereo is on. */
typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 vol; u8 pan; u8 p[7]; s32 handle; } Voice;
typedef struct { u32 voice; u32 mask; s16 left, right; } Attr;
extern u8 D_80049A98;
extern Attr D_80054C64;
extern Voice D_80054D44[];

static inline s32 find(s32 h) {
    s32 r = -1;
    u32 i = h & 0x1F;

    if (i < 24) {
        if (h == D_80054D44[i].handle) {
            r = i;
        }
    }
    return r;
}

void snd_set_effect_volume(s32 arg0, s32 vol) {
    s32 v, l, r;
    s32 pan;

    arg0 = find(arg0);
    if (arg0 != -1) {
        if (vol < 0) {
            vol = 0;
        }
        if (vol > 0x10000) {
            vol = 0x10000;
        }
        v = (vol * 0x3FFF) >> 16;
        D_80054D44[arg0].vol = v;
        pan = D_80054D44[arg0].pan;
        if (D_80049A98 != 0) {
            l = v * (0xFF - pan) / 255;
            r = v * pan / 255;
        } else {
            r = v;
            l = r;
        }
        D_80054C64.mask = 3;
        D_80054C64.voice = 1 << arg0;
        D_80054C64.left = l;
        D_80054C64.right = r;
        SpuSetVoiceAttr(&D_80054C64);
    }
}
