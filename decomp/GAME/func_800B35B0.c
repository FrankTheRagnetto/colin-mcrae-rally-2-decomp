/* hud_reset_split_times - Wipes the split times, positions and best times shown on the race screen for both players, and works out the progress bar again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 a, b, c, d, e, f; s32 g[12]; } R;
extern s8 D_800E11FC;
extern R D_800E1200[];
extern s32 D_800E1290[];
extern s8 D_800E1460[];
extern s32 D_800E1464[];
extern s32 D_800E1474;
extern s32 D_800E1478;
extern s32 D_800E1480[][3];
extern s8 D_800E14A8[];
extern s32 D_800E14B4[];
extern s8 D_800E14C0;
extern s8 D_800E14C4[];
extern s8 D_800E14C8[];
void hud_measure_checkpoint_distances(void);
void hud_layout_progress_bar(void);

void hud_reset_split_times(void) {
    s32 i, j;

    hud_measure_checkpoint_distances();
    D_800E11FC = 0;
    D_800E14C0 = 0;
    for (j = 0; j < 12; j++) {
        D_800E1290[j] = 0;
        D_800E1474 = 0;
        D_800E1478 = 0;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            D_800E1480[i][j] = -1;
        }
        D_800E1200[i].d = -1;
        D_800E1200[i].c = 0;
        for (j = 0; j < 12; j++) {
            D_800E1200[i].g[j] = 0;
        }
        D_800E1200[i].f = 0;
        D_800E1200[i].a = 0;
        D_800E1200[i].b = 0;
        D_800E1464[i] = 0;
        D_800E1460[i] = 0;
        D_800E14C8[i] = 0;
        D_800E14C4[i] = 0;
        D_800E14A8[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        D_800E14B4[i] = 0;
    }
    hud_layout_progress_bar();
}
