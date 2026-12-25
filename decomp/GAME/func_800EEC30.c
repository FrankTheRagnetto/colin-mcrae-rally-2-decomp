/* hud_draw_countdown_board - Draws the start signal of arcade races as a dark board of small dots, 18 across and 20 down, showing one of seven pictures as the countdown runs. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w; s16 h; u8 pad[0x30]; u8 ot[4]; } Screen;
extern Screen *D_80049A00;
extern u8 D_800EDA18[];
extern u8 D_800EDA1C[];
extern u8 D_800EDA20[];
extern u8 D_800EDA24[][20][33];
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
u8 gfx_is_split_screen();

static inline s32 ScrW(void) { return D_80049A00->w; }
static inline s32 ScrH(void) { return D_80049A00->h; }

void hud_draw_countdown_board(s32 arg0, s32 arg1) {
    Rect r;
    s32 cx;
    s32 dx;
    s32 dy;
    s32 y0;
    s32 i;
    s32 j;

    dx = ScrW() * 6 / 640;
    dy = ScrH() / 80;
    cx = ScrW() / 2;
    if (gfx_is_split_screen()) {
        y0 = (ScrH() - dy * 20) / 2 + 4;
    } else {
        y0 = (D_80049A00->h * 16) >> 8;

    }
    r.w = dx * 20;
    r.h = dy * 21 - 1;
    r.y = y0;
    r.x = cx + (-dx) * 9;
    gfx_draw_color_box(D_80049A00->ot, &r, D_800EDA18, 1);
    r.w = ScrW() / 160;
    r.h = ScrH() / 120;
    for (i = 8; i < 26; i++) {
        r.x = cx + dx * (i - 16);
        r.y = y0;
        for (j = 0; j < 20; j++) {
            if (D_800EDA24[arg1][j][i] != 0) {
                u8 *t;
                if (D_800EDA24[arg1][j][i] == 2) {
                    t = D_800EDA1C;
                } else {
                    t = D_800EDA20;
                }
                gfx_draw_color_box(D_80049A00->ot, &r, t, 1);
            }
            r.y += dy;
        }
        r.x += dx;
    }
}
