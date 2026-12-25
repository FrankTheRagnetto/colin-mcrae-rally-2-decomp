/* movie_get_next_frame_intro - Waits for the next compressed picture of the film to arrive from the disc, checks whether the film is over or may now be skipped, and sizes and centres the picture on screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RC;
typedef struct { u16 id, type, sec, nsec; u32 frame, size; u16 w, h; } ST;
typedef struct { u8 p[0x10]; RC rect[2]; RC slice; u8 q[8]; s32 id; } DEC;
typedef struct { s32 p; s16 w, h; } Scr;
extern Scr *D_80049A00;
extern u8 D_8005AE30[];
extern u8 D_8005C180;
extern s8 D_8005C182;
extern s8 D_8005C184;
extern u32 D_8005C188;
extern u32 D_8005C18C;
extern u32 D_8005C190;
extern s32 D_8005C194;
extern s32 D_8005C198;
extern RC D_8005C19C;
void func_8002865C(RC *, s32, s32, s32);
void puts(u8 *);
s32 func_80045CB8(s32 *, ST **);

s32 movie_get_next_frame_intro(DEC *arg0) {
    s32 addr;
    ST *sec;
    s32 cnt = 0x800000;
    s16 w;

    while (func_80045CB8(&addr, &sec) != 0) {
        if (--cnt == 0) {
            puts(D_8005AE30);
            return 0;
        }
    }
    if (sec->frame >= D_8005C18C || sec->frame < D_8005C188) {
        D_8005C182 = 1;
    }
    if (sec->frame >= D_8005C190) {
        D_8005C184 = 1;
    }
    D_8005C188 = sec->frame;
    if (D_8005C194 != sec->w || D_8005C198 != sec->h) {
        func_8002865C(&D_8005C19C, 0, 0, 0);
        D_8005C194 = sec->w;
        D_8005C198 = sec->h;
    }
    if (D_8005C180) {
        w = D_8005C194 * 3 / 2;
    } else {
        w = D_8005C194;
    }
    arg0->rect[0].w = arg0->rect[1].w = w;
    arg0->rect[0].h = arg0->rect[1].h = D_8005C198;
    arg0->slice.h = D_8005C198;
    arg0->slice.y = arg0->rect[arg0->id].y + (D_80049A00->h - D_8005C198) / 2;
    return addr;
}
