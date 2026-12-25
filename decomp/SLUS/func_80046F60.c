/* menu_set_line_next_page - Changes which page a given line opens; does nothing if that line is not of the page-opening kind. */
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

static inline Ent *get(Obj *o, s32 id) {
    s32 i = find(o, id);

    if (i != -1) {
        return &o->e[i];
    }
    return NULL;
}

void menu_set_line_next_page(Obj *arg0, s32 arg1, s32 arg2) {
    Ent *e = get(arg0, arg1);

    if (e != NULL && e->type == 2) {
        e->val = arg2;
    }
}
