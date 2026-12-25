/* hud_layout_progress_bar - Places the pieces of the stage progress bar at the top of the screen, one for each stretch between checkpoints, and colours each driven piece by whether the player was faster or slower there. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { Rect r[12]; Col c[12]; Rect mark, bar; } Row;
typedef struct { s32 a, b, c, d, e, f; s32 g[12]; } R;
typedef struct { s32 seg, len; } K;
typedef struct { s32 unk0; s16 w; s16 h; u8 pad[0x30]; u8 ot[4]; } Screen;
extern Screen *D_80049A00;
extern Col D_8005B8D0;
extern Col D_800D71E0;
extern Col D_800D71E4;
extern Col D_800D71E8;
extern Col D_800D71EC;
extern R D_800E1200[];
extern s32 D_800E1290[];
extern K D_800E12C0[];
extern Row D_800E1320[];
extern s32 D_800E1498;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 gfx_is_split_stacked(void);
u8 race_is_knockout_human_duel(void);
u8 race_get_view_count(void);
s32 hud_measure_checkpoint_distances(void);
#define W(k) ((D_80049A00->w * (k)) >> 16)
#define H(k) ((D_80049A00->h * (k)) >> 16)

static inline u8 split(void) {
    if (race_get_view_count() < 2 || race_is_taking_turns() || race_get_game_mode() == 4) {
        if (!race_is_knockout_human_duel()) return 0;
    }
    return 1;
}

void hud_layout_progress_bar(void) {
    Col c = D_8005B8D0;
    s32 total = hud_measure_checkpoint_distances();
    s32 left, right, width;
    s32 i, j, dx, dy, len;

    if (split() && !gfx_is_split_stacked()) {
        left = W(0xC934) - 10;
        right = W(0xF400);
    } else {
        left = W(0xAB9B);
        right = W(0xF400);
    }
    width = right - left;
    if (total == 0) total = 1;
    if (D_800E1498 != 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 12; j++) {
                dx = 0;
                dy = 0;
                len = D_800E12C0[j].len;
                if (split()) {
                    if (gfx_is_split_stacked()) {
                        if (i == 1) dy = D_80049A00->h / 2;
                    } else if (i == 0) {
                        dx = -D_80049A00->w / 2;
                    }
                }
                D_800E1320[i].r[j].x = dx + left + (math_mul_fixed(math_div_fixed(len, total), width << 16) >> 16);
                D_800E1320[i].r[j].y = dy + H(0x1000);
                D_800E1320[i].r[j].h = H(0xAAC) + 1;
                D_800E1320[i].c[j] = D_800D71EC;
                if (j == D_800E1498) D_800E1320[i].r[j].x = dx + right;
                D_800E1320[i].c[j].r = D_800D71EC.r;
                D_800E1320[i].c[j].g = D_800D71EC.g;
                D_800E1320[i].c[j].b = D_800D71EC.b;
                D_800E1320[i].c[j].a = D_800D71E8.a;
                if (race_get_game_mode() != 4) {
                    if (D_800E1200[i].g[j] != 0) {
                        if (D_800E1200[i].g[j] - D_800E1200[i].g[j - 1] < D_800E1290[j] - D_800E1290[j - 1]) {
                            D_800E1320[i].c[j - 1] = D_800D71E0;
                        } else {
                            D_800E1320[i].c[j - 1] = D_800D71E4;
                        }
                    }
                } else {
                    if (D_800E1200[i].g[j] != 0) {
                        if (D_800E1200[(i + 1) % 2].g[j] == 0 || D_800E1200[i].g[j] < D_800E1200[(i + 1) % 2].g[j]) {
                            D_800E1320[i].c[j - 1] = D_800D71E0;
                        } else {
                            D_800E1320[i].c[j - 1] = D_800D71E4;
                        }
                    }
                }
            }
            for (j = 0; j < 12; j++) {
                D_800E1320[i].r[j].w = D_800E1320[i].r[j + 1].x - D_800E1320[i].r[j].x;
            }
        }
    }
}
