/* ai_pick_driving_style - Looks up, for the kind of road at this point, which racing line and which set of neural networks this rival should use. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s8 id, b, x, y; s32 p; } It;
typedef struct { s32 h; It it[16]; s32 n; } Q;
typedef struct { s32 a, key, c, d; } R;
typedef struct { u8 p0[0x1C]; Q *q[0x44]; R *r; } G;
extern G D_800E70C0;

void ai_pick_driving_style(s32 arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4) {
    s32 i;
    s32 key = D_800E70C0.r[arg2].key;

    for (i = 0; i < D_800E70C0.q[arg1]->n; i++) {
        if (key == D_800E70C0.q[arg1]->it[i].id) {
            *arg3 = D_800E70C0.q[arg1]->it[i].y;
            *arg4 = D_800E70C0.q[arg1]->it[i].x;
            return;
        }
    }
}
