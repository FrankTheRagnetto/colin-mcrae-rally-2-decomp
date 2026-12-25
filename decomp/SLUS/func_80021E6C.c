/* save_store_best_rally - Stores a player's rally result in their own record book if it is their best there: a better place wins, and with equal places the lower total time. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u32 a : 4; u32 b : 4; u32 c : 2; u32 d : 4; u32 e : 18; u32 f4; } R;
typedef struct { u32 id : 6; u32 b6 : 1; u32 used : 1; u32 v : 5; u32 rest : 19; R r; } Rec;
typedef struct { Rec r[3]; } Row;
typedef struct { u8 p[0x30]; Row rows[1]; } Save;
typedef struct { s32 pad[2]; s32 f8; s32 fC; s32 f10; s32 f14; } Sel;
typedef struct { u8 a, b; u8 p[8]; } S;
extern Sel D_80050584;
extern S D_80050604[];
R *race_get_player_rally_result(void);
s32 rand(void);
void save_copy_rally_result(R *, R *);
s32 race_get_player_car(u8);
s32 race_get_player_gearbox(u8);
void save_mark_profile_changed(s32);

static inline s32 less(R *a, R *b) {
    s32 x = a->a; s32 y = b->a; s32 r = x < y;
    if (x == y && a->f4 < b->f4) r = 1;
    return r;
}

s32 save_store_best_rally(s32 arg0, Save *arg1) {
    R *r = race_get_player_rally_result();
    Rec *q = &arg1->rows[D_80050584.f8].r[D_80050584.f10];
    R *d = &q->r;

    if (r != NULL) {
        if (less(r, d) || !q->used) {
            q->used = 1;
            q->v = rand();
            save_copy_rally_result(d, r);
            q->id = race_get_player_car(arg0);
            q->b6 = race_get_player_gearbox(arg0);
            save_mark_profile_changed(arg0);
            D_80050604[arg0].b = 1;
            return 1;
        }
    }
    return 0;
}

