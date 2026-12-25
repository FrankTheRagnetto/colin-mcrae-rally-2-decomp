/* menu_build_record_codes - Prepares the number codes shown beside a player's best results: one for each stage, rally, championship and arcade record. Each code packs the result, the car and the gearbox. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u32 who : 6; u32 gear : 1; u32 done : 1; u32 key : 24; } Flags;
typedef struct { u32 a : 4; u32 pad : 2; u32 b : 26; } Pair;
typedef struct { Flags f; u32 t; } Leg;
typedef struct { Pair p; u32 t; } Best;
typedef struct { Flags f; Best b; } Split;
typedef struct { Flags f; Pair p; s32 p8, pC; } Total;
typedef struct { Flags f; Pair p; s32 p8; } Champ;
typedef struct {
    Total total[3]; Split split[8][3]; Leg leg[8][12]; Champ champ[2][3]; u8 pad[0x24]; Leg last[3][3];
} Run;
typedef union {
        struct { u32 min : 4; u32 stage : 4; u32 row : 4; u32 who : 6; u32 sec : 6; u32 cs : 7; u32 gear : 1; } k0;
        struct { u32 min : 6; u32 stage : 3; u32 who : 6; u32 gear : 1; u32 sec : 6; u32 cs : 7; u32 row : 2; } k1;
        struct { u32 who : 6; u32 gear : 1; u32 b : 7; u32 a : 5; u32 row : 2; } k2;
        struct { u32 who : 6; u32 gear : 1; u32 b : 5; u32 a : 3; u32 row : 2; u32 cup : 2; } k3;
        struct { u32 who : 6; u32 gear : 1; u32 row : 3; u32 sec : 6; u32 cs : 7; u32 min : 6; } k4;
        u8 b[4];
} Code;
typedef struct { u32 type : 3; u32 key : 5; } Head;
extern u8 D_80054B6C[];
extern u8 D_800A4930[][11][25];
extern u8 D_800A51D0[][3][25];
extern u8 D_800A5430[][25];
extern u8 D_800A5480[][3][25];
extern u8 D_800A5520[][25];
void sys_fill_memory(void *, s32, s32);
Run *save_get_player_records(s32);
s32 strlen(u8 *);
void strcpy(u8 *, u8 *);
void menu_encode_record_code(s32, void *, void *, u8 *);
#define MIN(t) ((t) / 6000)
#define SEC(t) ((t) / 100 % 60)
#define CS(t) ((t) % 100)
#define SEAL(k) h.type = k; h.key = b->key; { u32 z = h.key * 2; for (d = (u8 *)&c, x = 0; x < 4; x++) *d++ ^= z; } 

static __inline__ void group(u8 *s) {
    s32 i, n;

    n = 0;
    strcpy(D_80054B6C, s);
    for (i = 0; i < strlen(D_80054B6C); i++) {
        s[n++] = D_80054B6C[i];
        if (((i + 1) & 3) == 0) s[n++] = ' ';
    }
    s[n] = 0;
}

void menu_build_record_codes(void) {
    Code c;
    Head h;
    Pair *p;
    Flags *b;
    Leg *a, *e;
    Best *q;
    s32 i, j;
    u32 x;
    s32 k, m, r, l;
    u8 *dst;
    u8 *d;

    sys_fill_memory(&c, 0, 8);
    for (i = 0; i < 8; i++) {
        for (j = 0; j < i % 2 + 10; j++) {
            a = &save_get_player_records(0)->leg[i][j];
            b = &save_get_player_records(0)->leg[i][j].f;
            if (b->done && MIN(a->t) < 16) {
                c.k0.stage = i;
                c.k0.row = j;
                c.k0.who = b->who;
                c.k0.gear = b->gear == 0;
                c.k0.min = MIN(a->t);
                c.k0.sec = SEC(a->t);
                c.k0.cs = CS(a->t);
                SEAL(0);
                menu_encode_record_code(0, &c, &h, D_800A4930[i][j]);
                group(D_800A4930[i][j]);
            } else {
                D_800A4930[i][j][0] = 0;
            }
        }
    }
    for (k = 0; k < 3; k++) {
        for (i = 0; i < 8; i++) {
            q = &save_get_player_records(0)->split[i][k].b;
            b = &save_get_player_records(0)->split[i][k].f;
            if (b->done && MIN(q->t) < 64) {
                c.k1.stage = i;
                c.k1.who = b->who;
                c.k1.gear = !b->gear;
                c.k1.min = MIN(q->t);
                c.k1.sec = SEC(q->t);
                c.k1.cs = CS(q->t);
                c.k1.row = k;
                SEAL(1);
                menu_encode_record_code(0, &c, &h, D_800A51D0[i][k]);
                group(D_800A51D0[i][k]);
            } else {
                D_800A51D0[i][k][0] = 0;
            }
        }
    }
    for (k = 0; k < 3; k++) {
        p = &save_get_player_records(0)->total[k].p;
        b = &save_get_player_records(0)->total[k].f;
        if (b->done) {
            c.k2.a = p->a;
            c.k2.b = p->b;
            c.k2.row = k;
            c.k2.who = b->who;
            c.k2.gear = !b->gear;
            SEAL(2);
            menu_encode_record_code(0, &c, &h, D_800A5430[k]);
            group(D_800A5430[k]);
        } else {
            D_800A5430[k][0] = 0;
        }
    }
    for (k = 0; k < 3; k++) {
        for (m = 0; m < 2; m++) {
            save_get_player_records(0);
            b = &save_get_player_records(0)->champ[m][k].f;
            if (b->done) {
                c.k3.a = p->a;
                c.k3.b = p->b;
                c.k3.row = k;
                c.k3.who = b->who;
                c.k3.gear = !b->gear;
                c.k3.cup = m;
                SEAL(3);
                menu_encode_record_code(0, &c, &h, D_800A5480[m][k]);
                group(D_800A5480[m][k]);
            } else {
                D_800A5480[m][k][0] = 0;
            }
        }
    }
    for (j = 0; j < 8; j++) {
        e = &save_get_player_records(0)->last[j / 3][j % 3];
        b = &save_get_player_records(0)->last[j / 3][j % 3].f;
        if (b->done) { if (MIN(e->t) < 64) {
            c.k4.who = b->who;
            c.k4.gear = !b->gear;
            c.k4.row = j;
            c.k4.min = MIN(e->t);
            c.k4.sec = SEC(e->t);
            c.k4.cs = CS(e->t);
            SEAL(4);
            menu_encode_record_code(0, &c, &h, D_800A5520[j]);
            group(D_800A5520[j]);
        } else {
            D_800A5520[j][0] = 0;
        } } else { D_800A5520[j][0] = 0; }
    }
}
