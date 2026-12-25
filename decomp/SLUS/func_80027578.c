/* snd_play_effect - Starts a sound effect at a given volume on a free voice and returns a ticket to control it later, or -1 if it cannot play. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u32 addr : 19, rate : 8, env : 5; } Desc;
typedef struct { u16 a, b; } Env;
typedef struct { s32 f0; u16 n; Desc *desc; Env *env; s16 *first; u8 *cnt; } Bank;
typedef struct { s32 f0; u8 vol, pan, f6, state, bank, note; s32 id; } Ch;
typedef struct {
    u32 voice, mask;
    s16 vl, vr, ml, mr, xl, xr;
    u16 f14, pitch, note, f1A;
    u32 addr, loop;
    s32 am, sm, rm;
    u16 ar, dr, sr, rr, sl, adsr1, adsr2;
} Attr;
extern s32 D_80049A94;
extern s32 D_80049A9C;
extern Attr D_80054C64;
extern Bank *D_80054D24[];
extern Ch D_80054D44[];
extern s32 D_80054EC4[];
void SpuSetVoiceAttr(Attr *);
void snd_set_effect_volume(s32, s32);

static __inline__ s32 find(void) {
    s32 i, k, n;

    for (i = 0; i < 24; i = n) {
        n = i + 1; k = (D_80049A9C + n) % 24;
        if (D_80054D44[k].note == 0xFF && D_80054D44[k].state == 1) {
            D_80049A9C = k;
            return k;
        }
    }
    return -1;
}

s32 snd_play_effect(u32 arg0, s32 arg1) {
    s32 ch, idx, bank, sub, id;
    s32 note;
    Desc *d;

    ch = find();
    if (ch != -1) {
        idx = arg0 & 0x7F;
        bank = (s32)(arg0 & 0xFF00) >> 8;
        sub = (arg0 >> 16) & 0xFF;
        id = (ch & 0x1F) | ((arg0 & 0xFFFFF) << 8);
        if (bank >= 0 && bank < D_80049A94 && idx < D_80054D24[bank]->n && D_80054D24[bank] != NULL && sub < D_80054D24[bank]->cnt[idx]) {
            note = D_80054D24[bank]->first[idx] + sub;
            d = &D_80054D24[bank]->desc[note];
            D_80054C64.mask = 0x700E3;
            D_80054C64.voice = 1 << ch;
            D_80054C64.vl = 0;
            D_80054C64.vr = 0;
            D_80054C64.note = d->rate << 8;
            D_80054C64.pitch = 0x3C00;
            D_80054C64.loop = D_80054C64.addr = d->addr;
            D_80054C64.adsr1 = D_80054D24[bank]->env[d->env].a;
            D_80054C64.adsr2 = D_80054D24[bank]->env[d->env].b;
            SpuSetVoiceAttr(&D_80054C64);
            D_80054EC4[ch] = 1;
            D_80054D44[ch].vol = 0x80;
            D_80054D44[ch].pan = 0x3C;
            D_80054D44[ch].bank = bank;
            D_80054D44[ch].note = note;
            D_80054D44[ch].f0 = 0;
            D_80054D44[ch].f6 = 0;
            D_80054D44[ch].id = id;
            D_80054D44[ch].state = 2;
            snd_set_effect_volume(id, arg1);
            return id;
        }
    }
    return -1;
}
