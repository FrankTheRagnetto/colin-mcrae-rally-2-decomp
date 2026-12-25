/* save_build_slot_labels - After the memory card file is read, checks its four saved championships and writes a line for each: players' names, difficulty, rally and stage, or a standard text if the slot holds no valid save. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 s[12]; } Nm;
typedef struct {
    s32 magic, size, a, b;
    u32 p0 : 7, kind : 3, cnt : 4, p1 : 18;
    u8 p2[0xA4 - 0x14];
    Nm names[140]; u8 p5[8];
    u32 q0 : 8, month : 5, day : 5, q1 : 14;
    u8 p3[16];
    s32 na, nb;
    u8 p4[0x780 - 0x758];
} Save;
extern u8 D_80054B6C[];
extern u8 D_8005AE08[];
extern u8 D_8005AE0C[];
extern u8 D_8005AE14[];
extern u8 D_8005AE18[];
extern u8 D_8005AE20[];
extern u8 D_8005AE2C[];
extern s32 D_80074A58;
extern Save *D_80074A70;
extern u8 D_80074CED;
extern u8 D_80074CF8;
extern u8 *D_80074D00[];
extern u8 D_80078544[][0x80];
extern Save *D_80078744[];
s32 sprintf(u8 *, u8 *, ...);
u8 *text_get_string(s32);
void strcat(u8 *, u8 *);
void sys_free_memory(Save *);

static __inline__ u8 valid(Save *s) {
    if (s->magic == 0x1A2B3C4D && s->size == 0x758 && s->a == ~s->na && s->b == ~s->nb) {
        return 1;
    }
    return 0;
}

void save_build_slot_labels(void) {
    s32 i, j;
    Save *s, *q;

    for (i = 0; i < 4; i++) {
        D_80078744[i] = NULL;
        s = &D_80074A70[i];
        q = s;
        sprintf(D_80078544[i], text_get_string(0x12C));
        if (valid(s)) {
            D_80078744[i] = q;
            D_80078544[i][0] = D_8005AE08[0];
            for (j = 0; j < s->cnt; j++) {
                sprintf(D_80054B6C, D_8005AE0C, &s->names[j]);
                strcat(D_80078544[i], D_80054B6C);
                if (j < s->cnt - 1) {
                    strcat(D_80078544[i], D_8005AE14);
                }
            }
            sprintf(D_80054B6C, D_8005AE18, text_get_string(s->kind + 0x133));
            strcat(D_80078544[i], D_80054B6C);
            if (s->day + 1 == 11) {
                sprintf(D_80054B6C, D_8005AE20, D_80074D00[s->month], text_get_string(0x139));
            } else {
                sprintf(D_80054B6C, D_8005AE2C, D_80074D00[s->month], s->day + 1);
            }
            strcat(D_80078544[i], D_80054B6C);
        }
    }
    if (D_80074CED && D_80074CF8) {
        sys_free_memory(D_80074A70);
        D_80074CF8 = 0;
    }
    D_80074A58 = 0x2A;
}
