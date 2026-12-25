/* save_store_best_arcade_result - Stores a player's arcade championship result in their own record book if it is their best: a better place wins, then more points. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u32 a : 3, p3 : 2, b : 6, r : 21; s32 v; } T;
typedef struct { u32 f0 : 6, f6 : 1, f7 : 1, f8 : 5, r : 19; T t; } R;
typedef struct { u8 p[0x450]; R r[1][3]; } B;
typedef struct { u8 p[0x10]; s32 f10, f14; } G;
typedef struct { u8 p[3]; s8 f3; s16 q[3]; } K;
typedef struct { u8 p[0x18]; T t; } C;
extern G D_80050584;
extern K D_80050604[];
s32 race_get_player_car(u8);
s32 race_get_player_gearbox(u8);
void save_mark_profile_changed(s32);
C *race_get_player_results(s32);
void save_copy_arcade_result(T *, T *);
s32 rand(void);

static inline s32 better(T *a, T *b) {
    s32 x = a->a; s32 y = b->a; s32 r = x < y;
    if (x == y && a->b > b->b) r = 1;
    return r;
}

s32 save_store_best_arcade_result(s32 arg0, B *arg1) {
    T *t = &race_get_player_results(arg0)->t;
    R *r = &arg1->r[D_80050584.f14][D_80050584.f10];
    T *d = &r->t;

    if (t != NULL) {
        if (better(t, d) || r->f7 == 0) {
            r->f7 = 1;
            r->f8 = rand();
            save_copy_arcade_result(d, t);
            r->f0 = race_get_player_car(arg0);
            r->f6 = race_get_player_gearbox(arg0);
            save_mark_profile_changed(arg0);
            D_80050604[arg0].f3 = 1;
            return 1;
        }
        return 0;
    }
    return 0;
}
