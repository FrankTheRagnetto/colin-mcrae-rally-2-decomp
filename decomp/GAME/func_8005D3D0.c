/* gfx_set_sky_heights - Sets how high the sky dome, the horizon strip and the drifting layer sit, and flattens the bottom of the dome so it never hangs below the horizon. */
typedef short s16; typedef unsigned short u16; typedef int s32;
typedef struct { s16 x, y, z, w; } SV;
typedef struct { s32 a, b; SV *v; } Q;
extern s32 D_800D6A9C, D_800D6AA0, D_800D6AA4;
extern s32 *D_800D8F14;
extern s16 **D_800D8F20;
extern u16 *D_800D8F24;
extern u16 D_800D8F2A;
extern struct { s32 pad[5]; Q *q; } GetVideoMode_v2;

void gfx_set_sky_heights(s32 arg0, s32 arg1, s32 arg2) {
    s32 i, j, d, v;
    s16 y;
    s16 *p;
    SV *sv;

    if (arg0 > 0) {
        arg0 = 0;
    }
    if (D_800D6A9C != arg0 || D_800D6AA0 != arg1) {
        sv = GetVideoMode_v2.q->v;
        d = arg1 - arg0;
        for (i = 0; i < D_800D8F2A; i++) {
            v = D_800D8F14[i] < d ? d : D_800D8F14[i];
            y = v >> 11;
            if (sv[D_800D8F20[i][0]].y != y) {
                p = D_800D8F20[i];
                for (j = 0; j < D_800D8F24[i]; j++) {
                    sv[*p++].y = y;
                }
            }
        }
    }
    D_800D6A9C = arg0;
    D_800D6AA0 = arg1;
    D_800D6AA4 = arg2;
}
