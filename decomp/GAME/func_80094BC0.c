/* car_clear_damage_history - Empties one car's stored damage history: no remembered knocks, no worn components, no lost parts. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 b[12]; s8 id; } E13;
typedef struct { E13 e[20]; u8 x, y; } A;
typedef struct { u8 a[34]; u8 b[4]; u8 c[3]; } B;
typedef struct { A a[2]; B b[2]; } Obj;

void car_clear_damage_history(Obj *o) {
    s32 i;

    o->a[1].x = 0;
    o->a[1].y = 0;
    for (i = 0; i < 20; i++) {
        o->a[1].e[i].id = -1;
    }
    for (i = 0; i < 34; i++) {
        o->b[1].a[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        o->b[1].b[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        o->b[1].c[i] = 0;
    }
    o->a[0] = o->a[1];
    o->b[0] = o->b[1];
}
