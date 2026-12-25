/* trk_is_same_object_look - Checks whether a roadside object uses exactly the same set of materials as a model already prepared, so that one model can serve for all objects of that kind. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u16 a, b; } Key;
typedef struct { u8 p[6]; u8 key; u8 p2[5]; } E12;
typedef struct { u8 p[3]; u8 key; u8 p2[12]; } E16;
typedef struct { u16 first, n; E12 *e; } L0;
typedef struct { u16 n; E16 *e; } L1;
typedef struct { s32 f0; Key *keys; u8 p[0x10]; L0 l; } A0;
typedef struct { Key *keys; u8 p[0xC]; L1 l; } A1;
extern Key *D_800E19B0[];
extern u8 D_800E19C8[];

s32 trk_is_same_object_look(A0 *arg0, A1 *arg1) {
    s32 i, j, at;
    u16 cnt;
    u8 found, ok;
    Key *k;
    L0 *l;
    L1 *m;

    if (arg0 != NULL && arg1 != NULL) {
    for (i = 0; i < 5; i++) {
        D_800E19B0[i] = NULL;
        D_800E19C8[i] = 0;
    }
    l = &arg0->l;
    cnt = 0;
    if (l != NULL) {
        E12 *e = l->e;
        e += arg0->l.first;
        for (i = 0; i < l->n; i++) {
            found = 0;
            k = &arg0->keys[e[i].key];
            for (j = 0; j < cnt; j++) {
                if (D_800E19B0[j]->a == k->a && D_800E19B0[j]->b == k->b) {
                    found = 1;
                    j = cnt;
                }
            }
            if (!found && cnt < 5) {
                D_800E19B0[cnt] = k;
                cnt++;
            }
        }
    }
    m = &arg1->l;
    ok = 1;
    if (m != NULL) {
        E16 *e = m->e;
        for (i = 0; i < m->n; i++) {
            found = 0;
            at = -1;
            k = &arg1->keys[e[i].key];
            for (j = 0; j < cnt; j++) {
                if (D_800E19B0[j]->a == k->a && D_800E19B0[j]->b == k->b) {
                    found = 1;
                    at = j;
                    j = cnt;
                }
            }
            if (found) {
                D_800E19C8[at] = 1;
            } else {
                ok = 0;
                i = m->n;
            }
        }
    }
    if (ok) {
        for (i = 0; i < cnt; i++) {
            if (D_800E19C8[i] == 0) {
                ok = 0;
                i = cnt;
            }
        }
        if (ok) {
            return 1;
        }
    }
    }
    return 0;
}
