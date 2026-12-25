/* menu_build_car_list - Fills the car choice with the cars the current player may drive, won or opened by a secret name, puts the cursor on the car used last and measures the names. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 f0; s16 f4; u8 p6[14]; } I;
typedef struct { u8 p[6]; s8 n, cur; u8 q[8]; I it[1]; } M;
typedef struct { s32 f0, f4, n; s32 w[21]; s32 f60, f64, f68, f6C; M *f70; } L;
typedef struct { s32 p; s16 w, h; } Scr;
typedef struct { u8 p[0xF4]; s32 w[1]; } W;
extern Scr *D_80049A00;
extern s8 D_80054B6C[];
extern W D_8009AF90;
extern s32 D_8009B530[];
extern u8 D_8009B588;
s32 text_measure_width(s32, s8 *);
u8 save_is_car_available(s32, s32, s32);
u8 race_get_player_car(u8);
void text_to_lowercase(s8 *);
s8 *text_get_string(s32);
void strcpy(s8 *, s8 *);
L *menu_get_car_strip(void);
void menu_set_active_pad(s32);

static inline s32 last(void) {
    return (u8)race_get_player_count() - 1;
}

static inline s32 last8(void) {
    return race_get_player_count() - 1;
}

void menu_build_car_list(M *arg0) {
    s32 n = 0;
    s32 i;
    L *l;

    menu_set_active_pad(last() - D_8009B588);
    menu_get_car_strip()->f70 = arg0;
    arg0->cur = 0;
    for (i = 0; i < 21; i++) {
        if (save_is_car_available(last() - D_8009B588, i, 1)) {
            D_8009B530[n] = i;
            arg0->it[n].f4 = i + 0x98;
            if (i == race_get_player_car(last8() - D_8009B588)) {
                arg0->cur = n;
            }
            n++;
        }
    }
    arg0->n = n;
    l = menu_get_car_strip();
    l->f0 = 0;
    l->f4 = 0;
    l->f64 = arg0->cur;
    l->f68 = arg0->cur;
    l->f60 = D_80049A00->w * 24 / 640;
    l->n = arg0->n;
    l->f0 = 0;
    l->f4 = 0;
    for (i = 0; i < l->n; i++) {
        strcpy(D_80054B6C, text_get_string(arg0->it[i].f4));
        text_to_lowercase(D_80054B6C);
        D_8009AF90.w[i] = text_measure_width(2, D_80054B6C);
    }
}
