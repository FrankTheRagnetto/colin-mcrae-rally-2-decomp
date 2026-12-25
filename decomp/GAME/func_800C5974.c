/* snd_vary_tyre_samples - Keeps road noise from sounding like a loop: every half to three quarters of a second it swaps the road and skid sounds for another recording of the same surface, picked at random. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 p0[0x18];
    s16 id;
    s16 p1A;
    s32 a[10];
    s32 b[10];
    u32 t[10];
    u8 lvl[10];
    u8 p9E[0xA];
    s32 fA8;
    u8 pAC[8];
} Item;
typedef struct {
    s8 n[2][2];
    s8 link;
    u8 p5[7];
    s32 snd[2][2];
} Def;
extern Item D_800E1FA8[];
extern Def D_800D7A6C[];
extern u8 D_800E1F98[];
s32 snd_get_effect_volume(s32);
s32 snd_is_playing(s32);
u32 race_get_stopwatch(s32);
void snd_start_tyre_sample(s32, s32, s32, s32, s32);
static __inline__ void Stop(s32 i, s32 n) {
    snd_stop_effect(D_800E1FA8[i].a[n]);
    D_800E1FA8[i].a[n] = -1;
}
static __inline__ s32 Pick(s32 i, s32 k, s32 n) {
    s32 last = D_800E1FA8[i].b[k];
    s32 r;
    if (n == 1) return 0;
    do {
        r = rand() % n;
    } while (r == last);
    return r << 16;
}
void snd_vary_tyre_samples(s32 arg0) {
    Item *p = &D_800E1FA8[arg0];
    Def *d;
    s32 i;
    s32 v;
    if (p->id != -1) {
        d = &D_800D7A6C[D_800D7A6C[p->id].link];
        for (i = 0; i < 10; i++) {
            if (i == 4 && p->id == 25) continue; if (p->a[i] != -1 && (u8)snd_is_playing(p->a[i]) && p->t[i] < race_get_stopwatch(arg0)) {
                switch (i) {
                case 4:
                    if (d->n[0][D_800E1F98[arg0]] >= 2 && p->fA8 == 25) {
                        v = snd_get_effect_volume(p->a[4]);
                        Stop(arg0, 4);
                        snd_start_tyre_sample(arg0, d->snd[0][D_800E1F98[arg0]] + Pick(arg0, 4, d->n[0][D_800E1F98[arg0]]), i, v, 0);
                    }
                    break;
                case 5:
                    if (d->n[0][D_800E1F98[arg0]] >= 2) {
                        v = snd_get_effect_volume(p->a[5]);
                        Stop(arg0, 5);
                        snd_start_tyre_sample(arg0, d->snd[0][D_800E1F98[arg0]] + Pick(arg0, 5, d->n[0][D_800E1F98[arg0]]), i, v, 0);
                    }
                    break;
                case 7:
                    if (d->n[1][D_800E1F98[arg0]] >= 2) {
                        v = snd_get_effect_volume(p->a[7]);
                        Stop(arg0, 7);
                        snd_start_tyre_sample(arg0, d->snd[1][D_800E1F98[arg0]] + Pick(arg0, 7, d->n[1][D_800E1F98[arg0]]), i, v, 0);
                    }
                    break;
                case 6:
                    if (d->n[1][D_800E1F98[arg0]] >= 2 && p->fA8 == 25) {
                        v = snd_get_effect_volume(p->a[6]);
                        Stop(arg0, 6);
                        snd_start_tyre_sample(arg0, d->snd[1][D_800E1F98[arg0]] + Pick(arg0, 6, d->n[1][D_800E1F98[arg0]]), i, v, 0);
                    }
                    break;
                }
            }
        }
    }
}
