/* gfx_create_glow - Creates one glowing lamp: where it is, where it faces, its size, pictures, brightness and the object it is fixed to. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct {
    s32 id; V3 a; V3 b; s32 f1C, f20, f24, f28, f2C, f30;
    s32 f34, f38, f3C, f40, f44, f48, f4C; s8 f50; u8 f51; s32 f54;
} Obj;
extern s32 D_80049DD8;
extern s32 D_80049DDC;
extern Obj *D_80057E78;

Obj *gfx_create_glow(s32 arg0, V3 *arg1, V3 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u8 arg10, s32 arg11, s32 arg12) {
    Obj *o = NULL;
    s32 i;

    if (D_80049DD8 < D_80049DDC) {
        for (i = 0; i < D_80049DDC; i++) {
            Obj *p = &D_80057E78[i];
            if (p->id == 0) {
                o = p;
                break;
            }
        }
    }
    if (o == NULL) {
        return NULL;
    }
    o->id = arg0;
    o->a = *arg1;
    if (arg2 == NULL) {
        o->b.x = 0;
        o->b.y = 0;
        o->b.z = 0;
    } else {
        o->b = *arg2;
    }
    o->f50 = 1;
    o->f51 = arg10;
    o->f34 = arg4;
    o->f38 = arg5;
    o->f48 = arg6;
    o->f4C = arg7;
    o->f3C = arg8;
    o->f54 = arg9;
    o->f40 = arg12;
    D_80049DD8++;
    return o;
}
