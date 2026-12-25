/* replay_start_recording - Starts recording a car's run: marks the recording as active, empties it and stores the car's full starting state, or a lighter one for the simple kind. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 w[0x484 / 4]; } Body; //=484
typedef struct {
    u8 p0[0x758];
    s32 f758;
    u8 p1[0x38C];
    s32 fAE8;
    u8 p2[0x14];
    s8 fB00;
    u8 p3[0x1F];
} Phys;
typedef struct { s32 w[6]; } Prog; //=18
typedef struct { s32 w[0x30 / 4]; } Rot; //=30
typedef struct {
    u8 p0[0x48];
    Rot rot;
} Src;
typedef struct { Src *src; s32 w[0x8C / 4]; } Part;
typedef struct { Part a; Rot b; } PartRec; //=C0
typedef struct {
    Body body;
    Phys phys;
    Prog prog;
    PartRec part[32];
    s16 f27BC;
    s16 f27BE;
    u8 kind;
    u8 p0[0x37];
    s8 on;
} Full;
typedef struct {
    s32 f0;
    Prog prog;
    s16 f1C;
    s16 f1E;
    u8 kind;
    u8 p0[0x37];
    s8 on;
} Ghost;
typedef struct { u8 p[2]; u8 flags; } Hdr;
typedef struct {
    s8 id;
    u8 b1;
    u8 b2;
    u8 busy;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 full;
    u8 car;
    u8 p0[0x3];
    Full *f;
    u8 p1[0x8];
    Ghost *g;
    u8 p2[0x8];
    Hdr *hdr;
    u8 p3[0x4];
    s16 n;
    u8 p4[0x2];
    s16 *cnt;
} Rec;
typedef struct { u8 type, b, kind; u8 p[5]; } Pl;
typedef struct { s32 n; Pl *pl; } Setup;
#define PR (PartRec *)(i * 0xC0 + (u32)f + 0xFBC)
Setup *race_get_state_table(void);
void car_engage_first_gear(Phys *);
Body *car_get_damage_record(s32);
void car_reset_for_new_run(s32, s32, s32);
Phys *car_get(s32);
void car_stub_on_restart(s32);
Part *car_get_extra_part(s32, s32);
s32 car_get_extra_part_count(void);
Prog *trk_get_car_route_record(s32);

static inline void ghost(Rec *r, u8 n) {
        Ghost *g = r->g;
        Phys *p = car_get(n);
        g->f0 = p->f758;
        car_reset_for_new_run(n, 1, 1);
        car_stub_on_restart(n);
        p->f758 = g->f0;
        if (p->fAE8 != 1) car_engage_first_gear(p);
        p->fB00 = 1;
        g->prog = *trk_get_car_route_record(n);
        r->b6 = 0;
}

static inline void full(Rec *r, u8 n) {
        Full *f = r->f;
        Phys *p = car_get(n);
        s16 i;
        f->body = *car_get_damage_record(n);
        f->phys = *p;
        if (n == 0) {
            for (i = 0; i < car_get_extra_part_count(); i++) {
                Part *q = car_get_extra_part(n, i);
                PartRec *pr = PR;
                pr->a = *q;
                pr->b = q->src->rot;
            }
        }
        f->prog = *trk_get_car_route_record(n);
        r->b6 = 0;
}

static inline void full2(Rec *r, s32 n) {
        Full *f = r->f;
        Phys *p = car_get(n);
        s16 i;
        f->body = *car_get_damage_record(n);
        f->phys = *p;
        if (n == 0) {
            for (i = 0; i < car_get_extra_part_count(); i++) {
                Part *q = car_get_extra_part(n, i);
                PartRec *pr = PR;
                pr->a = *q;
                pr->b = q->src->rot;
            }
        }
        f->prog = *trk_get_car_route_record(n);
        r->b6 = 0;
}

s32 replay_start_recording(Rec *r, s8 id, u8 car) {
    if (r != NULL && r->b1 == 0 && r->busy == 0) {
    r->id = id;
    r->car = car;
    r->busy = 1;
    r->n = 0;
    r->b4 = 1;
    *r->cnt = 0;
    r->hdr->flags &= 0xC0;
    if (r->full) {
        r->f->kind = race_get_state_table()->pl[r->car].kind;
        r->f->f27BC = 0;
        r->f->f27BE = 0;
        r->f->on = 1;
    } else {
        r->g->kind = race_get_state_table()->pl[r->car].kind;
        r->g->f1C = 0;
        r->g->f1E = 0;
        r->g->on = 1;
    }
    if (r->full) {
        full(r, car);
    } else {
        ghost(r, car);
    }
    return 1;
    }
    return 0;
}
