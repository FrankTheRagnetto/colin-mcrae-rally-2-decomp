/* save_insert_championship_record - Puts a player's finished championship into the top five of that difficulty, moving the others down; at equal place it favours the one with fewer points, which looks like a slip. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u32 a : 4, b : 2, c : 8, d : 18; s32 u4; u8 t[4]; } T;
typedef struct { u8 name[4]; u32 a : 6, b : 1, c : 7, d : 4, e : 14; u8 t[4]; } R;
typedef struct { R r[5]; } B;
extern s32 D_80050594;
extern s8 D_80050636;
B *save_get_records_table(void);
s32 race_get_player_car(u8);
s32 race_get_player_gearbox(u8);
T *race_get_player_results(s32);
void save_copy_championship_record(R *, R *);
void strcpy(u8 *, s32);

s32 save_insert_championship_record(s32 arg0, s32 arg1, s32 arg2) {
    T *t = race_get_player_results(arg1);
    B *b = &save_get_records_table()[D_80050594];
    s32 ret = 0;
    s32 less = 0;
    s32 i, j, k;


    for (i = 0; i < 5; i++) {
    R *r = &b->r[i];
    if (t != NULL) {
        if (t->a < r->d) less = 1;
        if (t->a == r->d && t->c < r->c) less = 1;
        if (less) {
            for (j = 4; j > i; j--) {
                R *q = &b->r[j - 1]; save_copy_championship_record(&b->r[j], q);
            }
            strcpy(r->name, arg2);
            r->a = race_get_player_car(arg1);
            r->b = race_get_player_gearbox(arg1);
            r->d = t->a;
            r->c = t->c;
            for (k = 0; k < 3; k++) {
                r->t[k] = t->t[k];
            }
            if (i == 0) ret |= 1;
            else ret |= 2;
            D_80050636 = 1;
            break;
        }
    }
    }
    return ret;
}
