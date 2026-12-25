/* trk_reset_start_lights - Turns all the starting lights off and puts the countdown sequence back to its first step for a restart. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { void *a, *b; s32 t; } E;
extern s32 D_800D8C44[];
extern u8 D_800E266C;
extern s32 D_800E267C;
extern E D_800E2680[];
extern u8 D_800E26E0;
extern u8 D_800E26E4;
extern s32 D_800E26E8;
void gfx_switch_glow(void *, s8);

void trk_reset_start_lights(void) {
    s32 i;

    D_800E266C = 0;
    D_800E26E0 = 1;
    if (D_800E26E4) {
        for (i = 0; i < D_800E267C; i++) {
            D_800E2680[i].t = 0;
            gfx_switch_glow(D_800E2680[i].a, 0);
            if (D_800D8C44[D_800E26E8])
                gfx_switch_glow(D_800E2680[i].b, 0);
        }
    }
}
