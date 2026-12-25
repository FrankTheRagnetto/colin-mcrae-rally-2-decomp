/* save_store_best_championship - Stores a player's championship result in their own record book if it is their best at that difficulty: a better place wins, then more points. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u32 a : 4, b : 2, c : 8, d : 18; } T;
typedef struct { u32 a : 6, b : 1, c : 1, d : 5, e : 19; T t; s32 p[2]; } R;
typedef struct { u8 a, b, c, d[7]; } Q;
extern s32 D_80050594;
extern Q D_80050604[];
s32 race_get_player_car(u8);
s32 race_get_player_gearbox(u8);
void save_mark_profile_changed(s32);
T *race_get_player_results(s32);
void save_copy_championship_result(T *, T *);
s32 rand(void);


s32 save_store_best_championship(s32 arg0, R *arg1) {
    T *t = race_get_player_results(arg0);

    if (t != NULL) {
        T *q;
        s32 x, y, r;

        arg1 += D_80050594;
        q = &arg1->t;
        x = t->a;
        y = q->a;
        r = x < y;
        if (x == y && t->c > q->c) r = 1;
        if (r || !arg1->c) {
            arg1->c = 1;
            arg1->d = rand();
            save_copy_championship_result(q, t);
            arg1->a = race_get_player_car(arg0);
            arg1->b = race_get_player_gearbox(arg0);
            save_mark_profile_changed(arg0);
            D_80050604[arg0].c = 1;
            return 1;
        }
        return 0;
    }
    return 0;
}
