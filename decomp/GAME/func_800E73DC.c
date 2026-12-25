/* ai_compute_rival_controls - Runs the neural networks chosen for this part of the road and hands back five values: steer one way, steer the other, throttle, brake, handbrake. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s8 a, b, c, d; } T;
typedef struct { T v[5]; } TT;
typedef struct { s32 unk0, unk4, unk8; } P;
typedef struct { u8 pad[0x34]; TT *a[40]; P *b[1]; } G;
extern G D_800E70C0;
extern s32 D_800E71F0[][12];
void ai_load_net_inputs(P *, s32, s32 (*)[12]);
void ai_run_neural_net(P *);

void ai_compute_rival_controls(s32 arg0, s32 *arg1, s32 arg2) {
    s32 mask = 0;
    s32 i, t;

    for (i = 0; i < 5; i++) {
        t = D_800E70C0.a[arg0]->v[i].b;
        if (t != 0) {
            if (!((mask >> t) & 1)) {
                mask |= 1 << t;
                ai_load_net_inputs(D_800E70C0.b[t], arg2, D_800E71F0);
                ai_run_neural_net(D_800E70C0.b[t]);
            }
            arg1[i] = D_800E71F0[D_800E70C0.b[t]->unk8 - 1][D_800E70C0.a[arg0]->v[i].a];
        }
    }
}
