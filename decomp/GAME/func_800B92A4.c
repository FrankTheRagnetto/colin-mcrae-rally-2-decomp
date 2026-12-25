/* replay_play_step - Plays back one tick of a recording: restores the start state the first time, then feeds the saved controls to the car as if a driver were pressing them. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 w[6]; } Pos;
typedef struct { s16 frame, tick; u8 val, pad; } Ev;
typedef struct { u8 pad0[0x27BC]; Ev ev[10]; u8 n; u8 pad1[3]; } Big;
typedef struct { s32 x0; Pos pos; Ev ev[10]; u8 n; u8 pad1[3]; } Small;
typedef struct { u8 b[4]; } Key;
typedef struct { u8 b[7]; } Pad;
typedef struct {
    u8 pad0[0x1B0]; Pad x1B0; u8 pad1B7[0x5A1]; s32 x758; u8 pad75C[0xB8]; s32 x814[4]; u8 pad824[0x2C4];
    s32 xAE8; u8 padAEC[0xF]; u8 xAFB, xAFC, xAFD, xAFE, xAFF, xB00; u8 padB01[0x1D]; u8 xB1E;
} Car;
typedef struct {
    u8 x0, x1, x2, x3, x4, x5, x6, x7, x8, x9, xA, xB;
    Big *big; Big *curBig; s32 x14; Small *small; Small *curSmall; s32 x20;
    Key *keys; s16 x28, stride, nseg, x2E; s16 *len; s16 seg, frame; u8 x38;
} Rep;
void cam_reset_draw_distance(s32);
void car_engage_first_gear(Car *);
Car *car_get(s32);
void car_stub_on_restart(s32);
void car_reset_for_new_run(s32, s32, s32);
void replay_restore_start_state(Big *, s32);
s32 replay_stop_playback(Rep *);
void trk_reset_knocked_objects(void);
Pos *trk_get_car_route_record(s32);
void trk_reset_weather(void);

static inline void start(u8 slot, Small *s) {
    Car *c = car_get(slot);

    car_reset_for_new_run(slot, 1, 1);
    car_stub_on_restart(slot);
    c->x758 = s->x0;
    if (c->xAE8 != 1) {
        car_engage_first_gear(c);
    }
    c->xB00 = 1;
    *trk_get_car_route_record(slot) = s->pos;
    trk_reset_weather();
    trk_reset_knocked_objects();
    cam_reset_draw_distance(slot);
}

static inline void apply(u8 slot, Key *k) {
    Car *c = car_get(slot);
    Pad *p = &c->x1B0;
    u8 v = k->b[3] & 0x3F;

    if (k->b[3] & 0x40) {
        p->b[0] = v;
        p->b[1] = 0;
    } else {
        p->b[0] = 0;
        p->b[1] = v;
    }
    p->b[2] = k->b[0] >> 2;
    p->b[3] = k->b[1] >> 2;
    p->b[5] = k->b[2] >> 7;
    p->b[4] = (k->b[1] & 3) - 1;
    p->b[6] = (k->b[2] >> 6) & 1;
    if (k->b[0] & 1) {
        c->xAFC = 1;
    } else {
        c->xAFC = 0;
    }
    if (k->b[0] & 2) {
        c->xAFD = 1;
    } else {
        c->xAFD = 0;
    }
    if (k->b[3] & 0x80) {
        c->xAFB = 1;
    } else {
        c->xAFB = 0;
    }
}

static inline u8 play(u8 slot, Key *k, u8 *t) {
    apply(slot, k);
    (*t)++;
    if (*t >= (k->b[2] & 0x3F)) {
        *t = 0;
        return 1;
    }
    return 0;
}

void replay_play_step(Rep *arg0) {
    Car *car;
    s16 *seg;
    s16 *frm;
    Ev *e;
    s32 i;
    s8 t;

    if (arg0 == 0) {
        return;
    }
    car = car_get(arg0->x8);
    if (arg0->x1 == 0 || car->xB1E != 0) {
        return;
    }
    seg = &arg0->seg;
    frm = &arg0->frame;
    if (arg0->x2 != 0) {
        if (*frm < 0) {
            if (arg0->x7 != 0) {
                replay_restore_start_state(&arg0->big[*seg], arg0->x8);
            } else {
                start(arg0->x8, &arg0->small[*seg]);
            }
            if (*frm != -1) {
                for (i = 3; i >= 0; i--) {
                    car->x814[i] = 0;
                }
            }
            (*frm)++;
            if (*frm < 0) {
                return;
            }
        }
        if (arg0->len[*seg] != 0) {
            if (play(arg0->x8, &arg0->keys[arg0->stride * *seg + *frm], &arg0->x9)) {
                (*frm)++;
            }
            t = -1;
            if (arg0->x7 != 0) {
                e = arg0->big[*seg].ev;
                for (i = 0; i < arg0->big[*seg].n; i++) {
                    if (*frm < e[i].frame) {
                        t = i;
                        i = arg0->big[*seg].n;
                    } else if (*frm == e[i].frame && arg0->x9 < e[i].tick) {
                        t = i;
                        i = arg0->big[*seg].n;
                    }
                }
            } else {
                e = arg0->small[*seg].ev;
                for (i = 0; i < arg0->small[*seg].n; i++) {
                    if (*frm < e[i].frame) {
                        t = i;
                        i = arg0->small[*seg].n;
                    } else if (*frm == e[i].frame && arg0->x9 < e[i].tick) {
                        t = i;
                        i = arg0->small[*seg].n;
                    }
                }
            }
            if (t == -1) {
                if (arg0->x7 != 0) {
                    t = arg0->big[*seg].n - 1;
                } else {
                    t = arg0->small[*seg].n - 1;
                }
            } else {
                t--;
            }
            if (t >= 0) {
                arg0->x38 = e[t].val;
            }
        }
        if (*frm == arg0->len[*seg]) {
            arg0->x2 = 0;
            (*seg)++;
            if (*seg == arg0->nseg) {
                replay_stop_playback(arg0);
            }
        }
    } else {
        *frm = 0;
        arg0->x9 = 0;
        arg0->x5 = 1;
        if (arg0->x7 != 0) {
            arg0->curBig = &arg0->big[*seg];
        } else {
            arg0->curSmall = &arg0->small[*seg];
        }
        arg0->x2 = 1;
    }
}
