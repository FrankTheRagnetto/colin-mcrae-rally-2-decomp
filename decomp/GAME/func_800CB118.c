/* trk_fade_start_lights - Each tick fades every starting lamp on or off to match the current step of the countdown, and stops once all are dark at the end. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { void *a, *b; s32 v; } L;
extern u8 D_800D8B64[][7][8];
extern s32 D_800D8C44[];
extern u8 D_800E266C;
extern s32 D_800E267C;
extern L D_800E2680[];
extern u8 D_800E26E0;
extern u8 D_800E26E4;
extern s32 D_800E26E8;
void gfx_switch_glow(void *, s8);
void gfx_set_glow_brightness(void *, s32);
void trk_fade_start_lights(void) {
    s32 i, n, t, d;
    if (D_800E26E4 != 0 && D_800E26E0 != 0) {
        n = 0;
        for (i = 0; i < D_800E267C; i++) {
            if (D_800E266C == 7) t = 0;
            else t = (D_800D8B64[D_800E26E8][D_800E266C][i] != 0) << 16;
            d = t - D_800E2680[i].v;
            if (__builtin_abs(d) < 0x3333) D_800E2680[i].v = t;
            else D_800E2680[i].v = d > 0 ? D_800E2680[i].v + 0x3333 : D_800E2680[i].v - 0x3333;
            if (D_800E2680[i].v > 0) {
                gfx_switch_glow(D_800E2680[i].a, 1);
                if (D_800D8C44[D_800E26E8] != 0) gfx_switch_glow(D_800E2680[i].b, 1);
            } else {
                gfx_switch_glow(D_800E2680[i].a, 0);
                if (D_800D8C44[D_800E26E8] != 0) gfx_switch_glow(D_800E2680[i].b, 0);
                n++;
            }
            gfx_set_glow_brightness(D_800E2680[i].a, D_800E2680[i].v);
            if (D_800D8C44[D_800E26E8] != 0) gfx_set_glow_brightness(D_800E2680[i].b, D_800E2680[i].v);
        }
        if (D_800E266C == 7 && n == D_800E267C) D_800E26E0 = 0;
    }
}
