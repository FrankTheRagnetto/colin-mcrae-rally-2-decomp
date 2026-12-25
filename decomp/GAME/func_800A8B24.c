/* gfx_spawn_debris_bit - Creates one loose bit at a wheel, with a random upward push. It has either the colour it was given or one picked at random from five. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z, w; } V;
typedef struct { u8 r, g, b, a; } C;
typedef struct { s32 f0, f4; } Obj;
extern C D_800D7174[];
extern u8 D_800DED24[][4];
s32 rand(void);
s32 math_mul_fixed(s32, s32);
void func_80047868(s32, s32);
void math_scale_vector(V *, V *, s32);
void gfx_spawn_particle(s32, Obj *, V *, s32, s32, C *, s32, s32 *);
void gfx_spawn_debris_bit(s32 arg0, s32 arg1, Obj *arg2, V *arg3, s32 arg4, s32 arg5, s32 arg6, V *arg7, s32 arg8, u8 arg9, u8 arg10, u8 arg11, C *arg12) {
    V v;
    C c;
    s32 kind, t, k;
    if (arg0 > 0) return;
    kind = 0x10;
    if (arg9) {
        if (arg11) {
            if (arg1 == 0 || arg1 == 2) kind = 0x16;
            else kind = 0x17;
        } else if (arg10) {
            if (arg1 == 0 || arg1 == 2) kind = 0x14;
            else kind = 0x15;
        } else {
            if (arg1 == 0 || arg1 == 2) kind = 0x12;
            else kind = 0x13;
        }
    } else if (arg1 != 0 && arg1 != 2) kind = 0x11;
    func_80047868(arg7->x >> 4, arg7->z >> 4);
    t = math_mul_fixed(arg3->x, arg7->x) + math_mul_fixed(arg3->y, arg7->y) + math_mul_fixed(arg3->z, arg7->z);
    if (t < 0) t = -t;
    if (t > 0x4CCC) t = 0x4CCC;
    math_scale_vector(&v, arg7, t);
    v.x = arg3->x;
    v.y = arg3->y;
    v.z = arg3->z;
    v.y = rand() % 9830;
    if (!arg9) {
        k = rand() % 5;
        c.r = D_800D7174[k].r;
        c.g = D_800D7174[k].g;
        c.b = D_800D7174[k].b;
        c.a = 0xFF;
    } else {
        c.r = arg12->r;
        c.g = arg12->g;
        c.b = arg12->b;
        c.a = 0xFF;
    }
    gfx_spawn_particle(kind, arg2, &v, arg2->f4, 0, &c, D_800DED24[arg0][arg1], &arg0);
}
