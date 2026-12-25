/* snd_pick_tyre_surface - Decides which road surface the tyres should sound like: the one under most wheels, or the latest one touched if they disagree, then starts a half-second blend from the old sound. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct {
    s16 mat[4]; u32 t[4]; s16 cur, prev; u8 pad1C[0x84];
    s32 kind, prevKind, snd; u32 time; s32 pad;
} E;
typedef struct { u8 pad0[0xA4A]; s16 mat[4]; u8 padA52[0xB2]; u8 on[4]; } Car;
typedef struct { u8 pad0[4]; s8 alt; u8 pad5[3]; s32 kind; u8 padC[0x10]; } M;
extern M D_800D7A6C[];
extern Car *D_800DE5D0[];
extern E D_800E1FA8[];
u32 race_get_stopwatch(s32);
void snd_start_surface_change(s32, E *);
void snd_finish_surface_change(s32, E *);

void snd_pick_tyre_surface(s32 arg0) {
    s32 cnt[4];
    s32 i, j, m, best;
    u8 two, found;
    s32 bi, cur; u32 min; s32 kind;
    E *e;
    Car *c;

    e = &D_800E1FA8[arg0];
    c = D_800DE5D0[arg0];
    bi = 0; min = -1; cur = 0;
    for (i = 0; i < 4; i++) {
        m = -1;
        if (c->on[i] != 0) {
            m = c->mat[i];
            if ((u32)m > 30 || m == 16) m = -1;
        }
        if (e->mat[i] != m) e->t[i] = race_get_stopwatch(arg0);
        e->mat[i] = m;
    }
    best = 0;
    two = 1;
    for (i = 0; i < 4; i++) {
        cnt[i] = 0;
        for (j = 0; j < 4; j++) {
            if (e->mat[i] == e->mat[j]) cnt[i]++;
        }
        if (e->mat[i] == -1 && cnt[i] != 4) cnt[i] = 0;
        if (cnt[i] > best) {
            bi = i;
            best = cnt[i];
        }
        if (cnt[i] != 2) two = 0;
    }
    found = 0;
    for (i = 0; i < 4; i++) {
        if (cnt[i] > 2) { cur = e->mat[bi]; found = 1; break; }
        if (cnt[i] == 2 && !two) { cur = e->mat[bi]; found = 1; break; }
    }
    if (!found) {
        for (i = 0; i < 4; i++) {
            if (race_get_stopwatch(arg0) - e->t[i] < min) {
                cur = e->mat[i];
                min = race_get_stopwatch(arg0) - e->t[i];
            }
        }
    }
    if (cur == -1) {
        kind = 0;
        
    } else {
        kind = D_800D7A6C[D_800D7A6C[cur].alt].kind;
    }
    if (e->prevKind != kind || e->prev != cur) {
        if (e->snd != 25) snd_finish_surface_change(arg0, e);
        e->cur = cur;
        e->kind = kind;
        e->time = race_get_stopwatch(arg0);
        e->snd = e->prevKind * 5 + D_800E1FA8[arg0].kind;
        snd_start_surface_change(arg0, e);
        e->prevKind = e->kind;
        e->prev = e->cur;
    }
    if (e->snd != 25 && race_get_stopwatch(arg0) - e->time > 50) {
        snd_finish_surface_change(arg0, e);
        e->snd = 25;
    }
}
