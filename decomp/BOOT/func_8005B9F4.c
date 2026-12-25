/* movie_get_next_frame - Waits for the next film frame to arrive from the disc, notes whether the film is over or may now be skipped, and fits the picture to the frame's size. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern void *D_80049A00;
extern M2C_UNK D_8005AEC0;
extern u8 D_8005CEB4;
extern s8 D_8005CEB6;
extern s8 D_8005CEB8;
extern u32 D_8005CEBC;
extern u32 D_8005CEC0;
extern u32 D_8005CEC4;
extern s32 D_8005CEC8;
extern s32 D_8005CECC;
extern M2C_UNK D_8005CED0;

typedef struct { s32 a, b; u32 pos; s32 c; u16 w, h; } Hdr;
typedef struct { s16 x, y; s16 w, h; } It;
typedef struct { u8 pad[0x10]; It r[2]; s16 f20, f22; s16 f24, f26; s32 f28, f2C; s32 n; } Str;
s32 movie_get_next_frame(Str *arg0) {
    s32 sp10;
    Hdr *sp14;
    s32 i;
    u16 w;

    i = 0x800000;
    while (func_80045CB8(&sp10, &sp14) != 0) {
        if (--i == 0) {
            puts(&D_8005AEC0);
            return 0;
        }
    }
    if ((sp14->pos >= D_8005CEC0) || (sp14->pos < D_8005CEBC)) {
        D_8005CEB6 = 1;
    }
    if (sp14->pos >= D_8005CEC4) {
        D_8005CEB8 = 1;
    }
    D_8005CEBC = sp14->pos;
    if ((D_8005CEC8 != sp14->w) || (D_8005CECC != sp14->h)) {
        func_8002865C(&D_8005CED0, 0, 0, 0);
        D_8005CEC8 = sp14->w;
        D_8005CECC = sp14->h;
    }
    if (D_8005CEB4 != 0) {
        w = D_8005CEC8 * 3 / 2;
    } else {
        w = D_8005CEC8;
    }
    arg0->r[0].w = arg0->r[1].w = w;
    arg0->f26 = arg0->r[0].h = arg0->r[1].h = D_8005CECC;
    arg0->f22 = arg0->r[arg0->n].y + (((s16 *)D_80049A00)[3] - D_8005CECC) / 2;
    return sp10;
}
