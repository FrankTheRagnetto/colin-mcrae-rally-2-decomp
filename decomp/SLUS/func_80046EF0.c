/* menu_find_line_by_tag - Finds the line of a page that carries a given tag number, or nothing if there is none. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad0[7]; s8 type; s16 id; s16 padA; s32 val; s32 pad10; } Ent;
typedef struct { u8 pad0[6]; s8 n; u8 pad7[9]; Ent e[1]; } Obj;

static inline s32 find(Obj *o, s32 id) {
    s32 i;

    for (i = 0; i < o->n; i++) {
        Ent *e = &o->e[i];
        if (e->id == id) {
            return i;
        }
    }
    return -1;
}

Ent *menu_find_line_by_tag(Obj *arg0, s32 arg1) {
    s32 i = find(arg0, arg1);

    if (i == -1) {
        return NULL;
    }
    return &arg0->e[i];
}
