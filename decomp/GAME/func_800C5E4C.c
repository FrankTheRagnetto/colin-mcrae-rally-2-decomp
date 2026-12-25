/* snd_switch_tyre_sounds_for_view - When the camera changes, swaps the road-surface sounds already playing for the version recorded for the new kind of view, keeping the same loudness. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    u8 p0[0x18];
    s16 id;
    s16 p1A;
    s32 a[10];
    s32 b[10];
    u8 p6C[0x28];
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
void snd_stop_effect(s32);
void snd_start_tyre_sample(s32, s32, s32, s32, s32);

static __inline__ void Stop(s32 i, s32 n) {
    D_800E1FA8[i].b[n] = -1;
    snd_stop_effect(D_800E1FA8[i].a[n]);
    D_800E1FA8[i].a[n] = -1;
}
static __inline__ s32 Pick(s32 n) {
    s32 last = -1;
    s32 r;
    if (n == 1) return 0;
    do {
        r = rand() % n;
    } while (r == last);
    return r << 16;
}

void snd_switch_tyre_sounds_for_view(s32 arg0) {
    Item *p = &D_800E1FA8[arg0];
    Def *d;
    s32 i;
    s32 v;
    u8 z;

    if (p->id != -1) {
        d = &D_800D7A6C[D_800D7A6C[p->id].link];
        for (i = 0; i < 10; i++) {
            if (p->a[i] != -1 && (u8)snd_is_playing(p->a[i]) && (z = p->lvl[i]) != D_800E1F98[arg0]) {
if (z >> 8) { snd_stop_effect(0); snd_stop_effect(1); snd_stop_effect(2); }
                switch (i) {
                case 4:
                    if (p->fA8 == 25 && p->id != 25) {
                        v = snd_get_effect_volume(p->a[4]);
                        Stop(arg0, 4);
                        snd_start_tyre_sample(arg0, d->snd[0][D_800E1F98[arg0]] + Pick(d->n[0][D_800E1F98[arg0]]), i, v, 0);
                    }
                    break;
                case 5:
                    v = snd_get_effect_volume(p->a[5]);
                    Stop(arg0, 5);
                    snd_start_tyre_sample(arg0, d->snd[0][D_800E1F98[arg0]] + Pick(d->n[0][D_800E1F98[arg0]]), i, v, 0);
                    break;
                case 6:
                    if (p->fA8 == 25) {
                        v = snd_get_effect_volume(p->a[6]);
                        Stop(arg0, 6);
                        snd_start_tyre_sample(arg0, d->snd[1][D_800E1F98[arg0]] + Pick(d->n[1][D_800E1F98[arg0]]), i, v, 0);
                    }
                    break;
                case 7:
                    v = snd_get_effect_volume(p->a[7]);
                    Stop(arg0, 7);
                    snd_start_tyre_sample(arg0, d->snd[1][D_800E1F98[arg0]] + Pick(d->n[1][D_800E1F98[arg0]]), i, v, 0);
                    break;
                }
            }
        }
    }
}
