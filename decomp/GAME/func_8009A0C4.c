/* gfx_set_fade_darkness - Works out how dark the screen should be right now while it is fading. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_800DB708[];
extern s32 D_800DB728[];
extern s32 D_800DB748[];
extern s32 D_800DB768[];
extern u8 D_800DB7C0[];
u8 gfx_is_fading(u8);
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);

void gfx_set_fade_darkness(u8 i, s32 k, u8 f) {
    s32 v;

    if (gfx_is_fading(i) && (D_800DB7C0[i] == 0 || f == 0)) {
        v = math_mul_fixed(k, D_800DB728[i]) + math_mul_fixed(0x10000 - k, D_800DB768[i]);
        D_800DB708[i] = v < 0 ? math_div_fixed(-v, D_800DB748[i]) : math_div_fixed(v, D_800DB748[i]);
    }
}

