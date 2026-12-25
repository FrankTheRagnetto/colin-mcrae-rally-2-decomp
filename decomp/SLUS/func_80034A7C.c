/* SetDefDrawEnv - Sony library function (LIBGPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 clip[4]; s16 ofs[2]; s16 tw[4]; u16 tpage; u8 dtd, dfe, isbg, r0, g0, b0; } DRAWENV;
s32 GetVideoMode_v2();

DRAWENV *SetDefDrawEnv(DRAWENV *env, s32 x, s32 y, s32 w, s32 h) {
    s32 m = GetVideoMode_v2();
    env->clip[0] = x;
    env->clip[1] = y;
    env->clip[2] = w;
    env->tw[0] = 0;
    env->tw[1] = 0;
    env->tw[2] = 0;
    env->tw[3] = 0;
    env->r0 = 0;
    env->g0 = 0;
    env->b0 = 0;
    env->dtd = 1;
    env->clip[3] = h;
    if (m != 0) {
        env->dfe = h < 0x121;
    } else {
        env->dfe = h < 0x101;
    }
    env->ofs[0] = x;
    env->ofs[1] = y;
    env->tpage = 0xA;
    env->isbg = 0;
    return env;
}
