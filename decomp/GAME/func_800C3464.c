/* snd_start_surface_change - When the car moves onto a different kind of ground, starts the rolling and skidding sounds of the new surface and cuts those that should end at once. */
typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef struct { s8 a[2]; s8 b[2]; s8 next; u8 p5[7]; s32 wa[2]; s32 wb[2]; } Snd;
typedef struct { u8 p0[0x1C]; s32 h[10]; s32 id[10]; u8 p6C[0x48]; } Rec;
typedef struct { u8 p0[0x18]; s16 snd; u8 p1A[0x8E]; u32 kind; } Ev;
extern Snd D_800D7A6C[];
extern u8 D_800E1F98[];
extern Rec D_800E1FA8[];
void snd_stop_effect(s32);
s32 rand(void);
u8 snd_is_simple_mix(void);
void snd_start_tyre_sample(s32, s32, s32, s32, s32);

static inline s32 pick(s32 n, s32 prev) {
    s32 r;
    if (n == 1) {
        return 0;
    }
    do {
        r = rand() % n;
    } while (r == prev);
    return r << 16;
}
static inline void stop(s32 i, s32 k) {
    D_800E1FA8[i].id[k] = -1;
    snd_stop_effect(D_800E1FA8[i].h[k]);
    D_800E1FA8[i].h[k] = -1;
}
static inline void playA(s32 i, Snd *e, s32 k) {
    s32 r = pick(e->a[D_800E1F98[i]], -1);
    snd_start_tyre_sample(i, e->wa[D_800E1F98[i]] + r, k, 0, 0);
}
static inline void playB(s32 i, Snd *e, s32 k) {
    s32 r = pick(e->b[D_800E1F98[i]], -1);
    snd_start_tyre_sample(i, e->wb[D_800E1F98[i]] + r, k, 0, 0);
}
static inline void playC(s32 i, Snd *e, s32 k) {
    snd_start_tyre_sample(i, e->wa[D_800E1F98[i]], k, 0, 0);
}

void snd_start_surface_change(s32 arg0, Ev *arg1) {
    Snd *e = 0;

    if (arg1->snd != -1) {
        e = &D_800D7A6C[D_800D7A6C[arg1->snd].next];
    }
    switch (arg1->kind) {
    case 0:
        break;
    case 1:
        if (e != 0) {
            playA(arg0, e, 5);
        }
        break;
    case 2:
        if (e != 0) {
            playA(arg0, e, 5);
            playB(arg0, e, 7);
        }
        break;
    case 3:
        if (e != 0) {
            playC(arg0, e, 4);
            playB(arg0, e, 0);
            if (snd_is_simple_mix() == 0) {
                playB(arg0, e, 1);
                playB(arg0, e, 2);
                playB(arg0, e, 3);
            }
        }
        break;
    case 4:
        if (e != 0) {
            playA(arg0, e, 5);
            playB(arg0, e, 0);
            if (snd_is_simple_mix() == 0) {
                playB(arg0, e, 1);
                playB(arg0, e, 2);
                playB(arg0, e, 3);
            }
        }
        break;
    case 5:
        stop(arg0, 4);
        break;
    case 6:
        if (e != 0) {
            if (snd_is_simple_mix() != 0) {
                stop(arg0, 4);
            }
            playA(arg0, e, 5);
        }
        break;
    case 7:
        if (e != 0) {
            if (snd_is_simple_mix() != 0) {
                stop(arg0, 4);
            }
            playA(arg0, e, 5);
            playB(arg0, e, 7);
        }
        break;
    case 8:
        stop(arg0, 4);
        if (e != 0) {
            if (snd_is_simple_mix() == 0) {
                playB(arg0, e, 1);
                playB(arg0, e, 2);
                playB(arg0, e, 3);
            }
            playC(arg0, e, 4);
            playB(arg0, e, 0);
        }
        break;
    case 9:
        stop(arg0, 4);
        if (e != 0) {
            if (snd_is_simple_mix() == 0) {
                playB(arg0, e, 1);
                playB(arg0, e, 2);
                playB(arg0, e, 3);
            }
            playA(arg0, e, 5);
            playB(arg0, e, 0);
        }
        break;
    case 10:
        stop(arg0, 4);
        stop(arg0, 6);
        break;
    case 11:
        if (e != 0) {
            if (snd_is_simple_mix() != 0) {
                stop(arg0, 4);
                stop(arg0, 6);
            }
            playA(arg0, e, 5);
        }
        break;
    case 12:
        if (e != 0) {
            if (snd_is_simple_mix() != 0) {
                stop(arg0, 4);
                stop(arg0, 6);
            }
            playA(arg0, e, 5);
            playB(arg0, e, 7);
        }
        break;
    case 13:
        stop(arg0, 4);
        stop(arg0, 6);
        if (e != 0) {
            playC(arg0, e, 4);
            playB(arg0, e, 0);
            if (snd_is_simple_mix() == 0) {
                playB(arg0, e, 1);
                playB(arg0, e, 2);
                playB(arg0, e, 3);
            }
        }
        break;
    case 14:
        stop(arg0, 4);
        stop(arg0, 6);
        if (e != 0) {
            playA(arg0, e, 5);
            playB(arg0, e, 0);
            if (snd_is_simple_mix() == 0) {
                playB(arg0, e, 1);
                playB(arg0, e, 2);
                playB(arg0, e, 3);
            }
        }
        break;
    case 16:
        stop(arg0, 4);
        stop(arg0, 0);
        if (snd_is_simple_mix() == 0) {
            stop(arg0, 1);
            stop(arg0, 2);
            stop(arg0, 3);
        }
        if (e != 0) {
            playA(arg0, e, 5);
        }
        break;
    case 17:
        stop(arg0, 4);
        stop(arg0, 0);
        if (snd_is_simple_mix() == 0) {
            stop(arg0, 1);
            stop(arg0, 2);
            stop(arg0, 3);
        }
        if (e != 0) {
            playA(arg0, e, 5);
            playB(arg0, e, 7);
        }
        break;
    case 18:
        break;
    case 19:
        stop(arg0, 4);
        if (e != 0) {
            playA(arg0, e, 5);
        }
        break;
    case 15:
    case 20:
        stop(arg0, 4);
        stop(arg0, 0);
        if (snd_is_simple_mix() == 0) {
            stop(arg0, 1);
            stop(arg0, 2);
            stop(arg0, 3);
        }
        break;
    case 21:
        stop(arg0, 0);
        if (snd_is_simple_mix() == 0) {
            stop(arg0, 1);
            stop(arg0, 2);
            stop(arg0, 3);
        } else {
            stop(arg0, 4);
        }
        if (e != 0) {
            playA(arg0, e, 5);
        }
        break;
    case 22:
        stop(arg0, 4);
        stop(arg0, 0);
        if (snd_is_simple_mix() == 0) {
            stop(arg0, 1);
            stop(arg0, 2);
            stop(arg0, 3);
        }
        if (e != 0) {
            playA(arg0, e, 5);
            playB(arg0, e, 7);
        }
        break;
    case 23:
        stop(arg0, 4);
        if (e != 0) {
            playC(arg0, e, 4);
        }
        break;
    case 24:
        stop(arg0, 4);
        if (e != 0) {
            playA(arg0, e, 5);
        }
        break;
    }
}
