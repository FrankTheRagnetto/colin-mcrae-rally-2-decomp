/* ai_run_neural_net - Runs one of the rivals' small neural networks: multiplies the inputs by trained weights, adds them up and squashes the result, layer after layer. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 a, b, layers; s8 cnt[4]; s32 *w[1]; } Net;
typedef struct { u8 p[0x128]; s32 *tab; } Act;
extern Act D_800E70C0;
extern s32 D_800E71C0[][12];
extern s32 D_800E71F0[][12];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);

void ai_run_neural_net(Net *net) {
    s32 l, j, k, n, sum, x;
    s32 *w, *in;

    for (l = 1; l < net->layers; l++) {
        w = net->w[l];
        n = net->cnt[l - 1] + 1;
        for (j = 1; j <= net->cnt[l]; j++) {
            in = D_800E71C0[l];
            sum = 0;
            for (k = 0; k < n; k++) {
                if (*w != 0) {
                    sum += math_mul_fixed(*in, *w);
                }
                w++;
                in++;
            }
            if (l <= net->layers - 1) {
                x = math_div_fixed(sum, 0x10000000);
                if (x < 0) {
                    x = -x;
                    if (x >= 0x40) {
                        D_800E71F0[l][j] = -0x10000;
                    } else {
                        D_800E71F0[l][j] = -D_800E70C0.tab[x];
                    }
                } else if (x >= 0x40) {
                    D_800E71F0[l][j] = 0x10000;
                } else {
                    D_800E71F0[l][j] = D_800E70C0.tab[x];
                }
            } else {
                D_800E71F0[l][j] = sum;
            }
        }
    }
}
