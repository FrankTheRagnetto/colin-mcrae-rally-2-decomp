/* corner.c — the arcade race's box at the top right, in the place of GAME/800F70C4 (0x9E8 bytes): lap and clock on
 * the left, place on the right, as the game's, with the same air (3 points up and down, 6 at the sides) all round. */
#include "game.h"
extern const u8 D_8005B8F0[], D_8005B8F4[], D_8005B8F8[];    /* the game's "%s ", "%d" and "/" */
extern Col D_800D7200, D_800D7208;           /* box, words */
extern struct { u8 p[0x14]; s32 now; u8 q[0x30]; } D_800E1200[];     /* the running time of each player */
u8 func_8001CAE0(void); u8 func_8001CB10(void); u8 func_8001CB28(void); u8 func_80020F34(void); u8 func_80020F74(void);
u8 func_80021120(void); u8 func_80021298(void); u8 func_8002170C(void);
s32 func_80021724(void); s32 func_80021734(void); s32 func_800CA078(s32); s32 func_800E8C74(s32); s32 func_800E8E28(s32);
s32 func_80019CAC(s32 font, const void *text);
void boxed(void *list, Rect *box, const Col *colour, s32 see);        /* shared.c */
#define HIGH 32
#define TEXT 9                               /* from this point to the right and down; 0xC: to the left */

static s32 x, y;
static void word(s32 font, const void *form, const void *what) {
    func_800264A0(D_80054B6C, form, what);
    func_80019DF0(font, D_80054B6C, x, font ? y : y - 1, &D_800D7208, TEXT);      /* letters have an empty row on top */
    x += func_80019CAC(font, D_80054B6C);
}
/* apart, so that a division never follows too soon the one before (tools/compila.py, check) */
static __attribute__((noinline)) s32 over(s32 a, s32 b) { return a / b; }
static __attribute__((noinline)) s32 rest(s32 a, s32 b) { return a % b; }
static void count(s32 n) { word(7, D_8005B8F4, (void *)n); }

void corner(s32 p) {
    Screen *s = D_80049A00;
    Rect r;
    s32 ox = 0, oy = 0, rule = func_8002170C() ? func_80021724() : 0, lap, all, t = D_800E1200[p].now;
    if ((func_80021120() >= 2 && !func_8001CB10() && func_8001CAE0() != 4) || func_80020F74()) {     /* screen in two */
        if (func_8001CB28()) { if (p == 1) oy = s->h / 2; }
        else if (p == 0) ox = -s->w / 2;
    }
    r.w = ((s->w * 0x4865) >> 16) + 1;
    r.x = ox + ((s->w * 0xAB9B) >> 16);
    r.y = oy + ((s->h * 0x1000) >> 16);
    r.h = HIGH;
    boxed(s->list, &r, &D_800D7200, 0);
    x = r.x + 6;
    y = r.y + 3;
    lap = func_800CA078(p);
    all = func_80020F34();
    if (lap < 0) lap = 0;
    if (rule == 2) {
        word(0, D_8005B8F0, func_80034044(0xBC)); count(func_800E8E28(p)); word(0, D_8005B8F8, 0); count(func_80021734());
    } else if (func_8001CAE0() == 7 || rule == 1) {
        word(0, D_8005B8F0, func_80034044(0x2F)); count(rest(lap + 1, 100));
    } else if (!func_80021298()) {
        if (lap < all) lap++;
        word(0, D_8005B8F0, func_80034044(0x2F)); count(rest(lap, 100)); word(0, D_8005B8F8, 0); count(all);
    }
    func_800264A0(D_80054B6C, t < 0 ? "--:--.--" : "%.2d:%.2d.%.2d", rest(over(t, 6000), 100), rest(over(t, 100), 60), rest(t, 100));
    func_80019DF0(4, D_80054B6C, r.x + 6, y + 10, &D_800D7208, TEXT);
    x = r.x + r.w - 6;
    func_800264A0(D_80054B6C, D_8005B8F4, func_800E8C74(p) + 1);
    func_80019DF0(8, D_80054B6C, x, y, &D_800D7208, 0xC);
    func_80019DF0(0, func_80034044(0x99), x - 29 - 4, y - 1, &D_800D7208, 0xC);
}
