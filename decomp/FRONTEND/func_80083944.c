/* menu_open_knockout_player_count - Opens the choice of how many drivers take part in the knock-out challenge, one to eight; with fewer than two controllers plugged in only the first row can be chosen. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 f0; s16 f4; u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 4; s8 f7; s16 f8; s8 fA, fB; s32 fC; s32 f10; } I;
typedef struct { u8 p[6]; s8 n, cur; u8 q[8]; I it[1]; } M;
typedef struct { s32 f0, f4, n; s32 w[22]; s32 f64, f68, f6C; M *f70; } L;
extern s8 D_80054B6C[];
extern s32 D_8009AF84;
extern L D_8009B160;
s32 text_measure_width(s32, s8 *);
void text_to_lowercase(s8 *);
s32 pad_get_connected_mask(void);
s8 *text_get_string(s32);
void strcpy(s8 *, s8 *);
s32 menu_get_clock(void);

void menu_open_knockout_player_count(M *arg0) {
    L *l;
    s32 max;
    s32 i;

    arg0->n = 8;
    D_8009AF84 = pad_get_connected_mask();
    max = D_8009AF84 >= 2 ? 8 : 1;
    l = &D_8009B160;
    l->f6C = menu_get_clock();
    l->f70 = arg0;
    l->n = arg0->n;
    for (i = 0; i < arg0->n; i++) {
        strcpy(D_80054B6C, text_get_string(arg0->it[i].f4));
        text_to_lowercase(D_80054B6C);
        l->w[i] = text_measure_width(2, D_80054B6C);
        if (i < max) {
            arg0->it[i].b0 = 1;
        } else {
            arg0->it[i].b0 = 0;
        }
    }
    l->f0 = 0;
    l->f4 = 0;
    l->f64 = arg0->cur;
    l->f68 = arg0->cur;
}
