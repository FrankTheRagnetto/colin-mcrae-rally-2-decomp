/* save_count_new_records - When a rally or race session ends, counts the records each player has broken, adds them to the player's own tally and marks the overall record table as changed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 a, b, c, d; s16 e, f; u16 n; } R;
extern s32 D_80050584;
extern R D_80050604[];
extern R D_80050634;
void save_mark_unlocks_changed(void);
void save_count_new_record(s32);

void save_count_new_records(void) {
    s32 i, j;

    for (j = 0; j < 11; j++) {
        for (i = 0; i < D_80050584; i++) {
            if ((D_80050604[i].e >> j) & 1) {
                D_80050604[i].n++;
                save_count_new_record(i);
            }
        }
        if ((D_80050634.e >> j) & 1) {
            D_80050634.n++;
            save_mark_unlocks_changed();
        }
    }
    for (j = 0; j < 8; j++) {
        for (i = 0; i < D_80050584; i++) {
            if ((D_80050604[i].f >> j) & 1) {
                D_80050604[i].n++;
                save_count_new_record(i);
            }
        }
        if ((D_80050634.f >> j) & 1) {
            D_80050634.n++;
            save_mark_unlocks_changed();
        }
    }
    for (i = 0; i < D_80050584; i++) {
        if (D_80050604[i].c) {
            D_80050604[i].n++;
            save_count_new_record(i);
        }
        if (D_80050604[i].d) {
            D_80050604[i].n++;
            save_count_new_record(i);
        }
    }
    if (D_80050634.c) {
        D_80050634.n++;
        save_mark_unlocks_changed();
    }
    if (D_80050634.d) {
        D_80050634.n++;
        save_mark_unlocks_changed();
    }
}
