/* snd_set_effect_pitch - Makes a sound already playing higher or lower, as the engine does when the revs change. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[8]; u8 bank, prog; u16 pad; s32 id; } V;
typedef struct { s32 a, b; u32 *tones; } B;
typedef struct { u32 voice, mask; s16 vol[2], mode[2], volx[2]; u16 pitch, note, sample_note, envx; } AT;
extern AT D_80054C64;
extern B *D_80054D24[];
extern V D_80054D44[];
void SpuSetVoiceAttr(AT *);

static inline s32 find(s32 id) {
    s32 r = -1;
    u32 n = id & 0x1F;
    if (n < 24 && id == D_80054D44[n].id) r = n;
    return r;
}

void snd_set_effect_pitch(s32 arg0, u32 arg1) {
    arg0 = find(arg0);
    if (arg0 != -1) {
        u32 hi, lo, k; u32 *t; u32 b;
        do { hi = arg1 >> 8; } while (0);
        lo = arg1 & 0xFF; lo >>= 1;
        b = (u32)D_80054D44;
        arg1 = arg0 * sizeof(V);
        arg1 += b;
        t = D_80054D24[((V *)arg1)->bank]->tones + ((V *)arg1)->prog;
        D_80054C64.mask = 0x60;
        D_80054C64.voice = 1 << arg0;
        b = *t; D_80054C64.sample_note = (b >> 19) << 8;
        D_80054C64.note = lo | ((hi & 0xFF) << 8);
        SpuSetVoiceAttr(&D_80054C64);
    }
}
