/* replay_record_step - Once per tick, for each active recording, saves the driver's controls (not the car's path) and notes when the phase of the race changes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 a, b; u8 n : 6; u8 m : 2; u8 d; } Fr;
typedef struct { u16 f; s16 sub; u8 v; u8 p; } Key;
typedef struct { u8 p[0x27BC]; Key keys[10]; u8 n; u8 q[3]; } Big;
typedef struct { u8 p[0x1C]; Key keys[10]; u8 n; u8 q[3]; } Small;
typedef struct {
    u8 f0, f1, f2, on, run, f5, dirty, big_;
    u8 who;
    Big *big; s32 p10; Big *curBig;
    Small *small; s32 p1C; Small *curSmall;
    Fr *frames;
    s16 laps, maxf, lap;
    s16 *cnt;
} Rep;
typedef struct { u8 p0[0x1B0]; u8 pad[0xABA - 0x1B0]; s8 who; u8 p1[0x40]; u8 aFB, aFC, aFD; } Car;
typedef struct { u8 gear; u8 p[7]; } G;
typedef struct { s32 a; G *g; } Info;
extern Rep **D_800E1524[];
s32 *pad_get_state(s32);
Info *race_get_state_table(void);
Car *car_get(s32);
s8 car_get_pad_port(s32);
void replay_pack_controls(u8 *, Fr *, s32, s32, s32, s32);
u8 replay_controls_unchanged(Fr *, s32);
void replay_stop_recording(Rep *);

void replay_record_step(void) {
    s32 i, k, man, t;
    Rep *r;
    Fr *fr;
    s16 *cnt, *lap;
    Car *car;
    Key *key;
    Fr *g;
    s16 *c;
    Big *big;
    Small *small;
    u8 play, over, start, gear;

    for (i = 0; i < 10; i++) {
        r = NULL;
        if (D_800E1524[i] != NULL) {
            r = *D_800E1524[i];
        }
        if (r != NULL && r->on) {
            start = 0;
            play = 0;
            over = 0;
            if (r->f0 == 0) {
                if (r->run) {
                    play = 1;
                } else {
                    start = 1;
                }
            }
            cnt = &r->cnt[r->lap];
            lap = &r->lap;
            if (play && r->run) {
                fr = &r->frames[r->maxf * *lap + *cnt];
                if (!replay_controls_unchanged(fr, r->who)) {
                    ++*cnt;
                    if (*cnt == r->maxf) {
                        over = 1;
                    } else {
                        fr = &r->frames[r->maxf * r->lap + *cnt];
                        fr->n = 0;
                    }
                }
                if (!over) {
                    car = car_get(r->who);
                    k = *pad_get_state(car_get_pad_port(car->who));
                    man = 0;
                    if (k == 2 || k == 4) {
                        man = 1;
                    }
                    replay_pack_controls(car->pad, fr, man, car->aFB, car->aFC, car->aFD);
                    gear = race_get_state_table()->g[r->who].gear;
                    if (r->big_) {
                        big = &r->big[*lap];
                        if (gear != big->keys[big->n - 1].v) {
                            key = &big->keys[big->n];
                            key->v = gear;
                            key->f = *cnt;
                            key->sub = fr->n;
                            big->n++;
                            if (key->sub == 0) {
 t = r->frames[r->maxf * *lap + *cnt - 1].n; key->f--; key->sub = t; } else { key->sub--; }
                        }
                    } else {
                        small = &r->small[*lap];
                        if (gear != small->keys[small->n - 1].v) {
                            key = &small->keys[small->n];
                            key->v = gear;
                            key->f = *cnt;
                            key->sub = fr->n;
                            small->n++;
                            if (key->sub == 0) {
 t = r->frames[r->maxf * *lap + *cnt - 1].n; key->f--; key->sub = t; } else { key->sub--; }
                        }
                    }
                }
            }
            if (over) {
                r->run = 0;
                ++*cnt;
                ++*lap;
                if (*lap == r->laps) {
                    replay_stop_recording(r);
                }
            }
            if (start) {
                g = &r->frames[r->maxf * *lap];
                r->cnt[*lap] = 0;
                g->n = 0;
                r->dirty = 1;
                if (r->big_) {
                    r->curBig = &r->big[*lap];
                } else {
                    r->curSmall = &r->small[*lap];
                }
                r->run = 1;
            }
        }
    }
}
