/* SetDefDispEnv - Sony library function (LIBGPU). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; s16 sx, sy, sw, sh; u8 isinter, isrgb24, pad0, pad1; } DISPENV;
DISPENV *SetDefDispEnv(DISPENV *env, s32 x, s32 y, s32 w, s32 h) {
    env->x = x;
    env->y = y;
    env->w = w;
    env->sx = 0;
    env->sy = 0;
    env->sw = 0;
    env->sh = 0;
    env->isrgb24 = 0;
    env->isinter = 0;
    env->pad1 = 0;
    env->pad0 = 0;
    env->h = h;
    return env;
}
