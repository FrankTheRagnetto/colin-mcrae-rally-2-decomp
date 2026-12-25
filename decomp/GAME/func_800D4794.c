/* gfx_blend_light_settings - Mixes two sets of sky and light settings into one, by a given proportion. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 v[7]; u8 c[11][4]; u8 d[6]; u8 e[4]; s32 f54, f58; u8 f5C; } S;
s32 math_mul_fixed(s32, s32);
static inline s32 mix(u8 b, u8 a, s32 t) {
    s32 r;
    r = (math_mul_fixed((b << 16) - (a << 16), t) + (a << 16)) >> 16;
    if (r > 0xFF) r = 0xFF;
    return r;
}
void gfx_blend_light_settings(S *arg0, S *arg1, S *arg2, s32 arg3) {
    s32 i;
    for (i = 0; i < 11; i++) {
        arg0->c[i][0] = mix(arg2->c[i][0], arg1->c[i][0], arg3);
        arg0->c[i][1] = mix(arg2->c[i][1], arg1->c[i][1], arg3);
        arg0->c[i][2] = mix(arg2->c[i][2], arg1->c[i][2], arg3);
        arg0->c[i][3] = mix(arg2->c[i][3], arg1->c[i][3], arg3);
    }
    for (i = 0; i < 7; i++) arg0->v[i] = math_mul_fixed(arg2->v[i] - arg1->v[i], arg3) + arg1->v[i];
    for (i = 0; i < 6; i++) arg0->d[i] = mix(arg2->d[i], arg1->d[i], arg3);
    for (i = 0; i < 4; i++) arg0->e[i] = arg1->e[i];
    arg0->f54 = arg1->f54;
    arg0->f58 = arg1->f58;
    arg0->f5C = arg1->f5C;
}
