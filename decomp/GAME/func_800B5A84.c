/* hud_draw_progress_bar - Draws the stage progress bar: one coloured block per stretch between checkpoints, with the current stretch split into the part done and the part still to go, and thin marks between them. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { Rect r[12]; Col c[12]; Rect mark, bar; } Row;
typedef struct { s32 a, b, c, d, e, f; s32 g[12]; } R;
typedef struct { s32 unk0; s16 w; s16 h; u8 pad[0x30]; u8 ot[4]; } Screen;
typedef struct { s16 x, y; } Pos;
extern Screen *D_80049A00;
extern s32 D_800D71D8;
extern Col D_800D71F0;
extern Col D_800D7210;
extern R D_800E1200[];
extern Row D_800E1320[];
extern s32 D_800E1474;
extern s32 D_800E1498;
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 gfx_is_split_stacked(void);
u8 race_is_knockout_human_duel(void);
u8 race_get_view_count(void);
u8 race_is_time_trial(void);
void gfx_draw_color_box(u8 *, Rect *, Col *, s32);
#define W(k) ((D_80049A00->w * (k)) >> 16)
#define H(k) ((D_80049A00->h * (k)) >> 16)

static inline u8 split(void) {
    if (race_get_view_count() < 2 || race_is_taking_turns() || race_get_game_mode() == 4) {
        if (!race_is_knockout_human_duel()) return 0;
    }
    return 1;
}

void hud_draw_progress_bar(s32 arg0, Pos *arg1) {
    Rect a, r, b;
    Col col;
    s32 i;

    if (race_is_time_trial() && (D_800E1474 == D_800D71D8 || D_800E1474 == 0)) return;
    if (split() && !gfx_is_split_stacked()) {
        b.w = W(0x2ACC) + 1;
        b.x = W(0xC934);
    } else {
        b.w = W(0x4865) + 1;
        b.x = W(0xAB9B);
    }
    a.y = arg1->y + H(0x1000);
    a.h = H(0xAAC);
    for (i = 0; i <= D_800E1498; i++) {
        if (i != D_800E1200[arg0].c) {
            gfx_draw_color_box(D_80049A00->ot, &D_800E1320[arg0].r[i], &D_800E1320[arg0].c[i], 0);
        } else {
            D_800D7210 = D_800E1320[arg0].c[i];
            D_800D7210.a = 0xFF;
            gfx_draw_color_box(D_80049A00->ot, &D_800E1320[arg0].mark, &D_800D7210, 0);
            col = D_800E1320[arg0].c[i];
            gfx_draw_color_box(D_80049A00->ot, &D_800E1320[arg0].bar, &col, 0);
        }
        if (i > 0 && i < D_800E1498 - 1) {
            r = D_800E1320[arg0].r[i];
            r.w = 1;
            gfx_draw_color_box(D_80049A00->ot, &r, &D_800D71F0, 0);
        }
    }
}
