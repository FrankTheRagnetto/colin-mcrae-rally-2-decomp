/* panel.c — the box of times at the top left of a race, in the place of GAME/800B6404 (0x838 bytes): the same lines
 * as the game's, plus the record of the car being driven, under the track's record. */
#include "records.h"
#include "skins.h"
typedef struct { u8 p[0x150]; struct { u32 bits, time; } stage[8][12]; } OwnStages;
typedef struct { u8 p[0x654]; GameRec stage[8][11]; } GameStages;
extern s32 D_800D71DC;                       /* best lap of this session, */
extern u8 D_800E14A0[];                      /* and who drove it */
extern Col D_800D7214, D_800D7218, D_800D7238;       /* words, box, a time just beaten */
extern s8 D_800E14AC[];                      /* ticks left of the flash; which line flashes: */
extern u8 D_800E14B0[], D_800E14D0[], D_800E1470[], D_800E14CC[];
u8 func_8001CAE0(void); u8 func_8001CEE4(void); u8 func_8001E3D4(u8);
u8 func_80020E1C(void); u8 func_80020E7C(void); u8 func_80020ED8(void); u8 func_80020EE8(void); u8 func_8006E7E0(void);
s32 func_800CA0E4(s32); s32 func_800E8CB0(s32, s32); s32 func_8001515C(s32, s32);
void func_800B7900(s32, u8, s32, s32, s32, Col *, s32, u8 *, u8);

void edge(void *list, const Rect *box, const Col *colour, s32 down, s32 more);      /* shared.c */
void named(const u8 *name, s32 x, s32 y, s32 end);         /* always.c */
#define NAMES 49                             /* where the drivers' names start, after the longest label */
#define WIDER 36                             /* than the game's box: room for a long name before the time */
static s32 flash;
static s32 row, last;                        /* last: the bottom strip, a little higher: the same air as above */
static u8 synced;                            /* once a race is enough: its program comes fresh from the disc every time */

static u8 mix(s32 from, s32 to, s32 k) { return from + (to - from) * k / 4; }

/* three columns: what, who, time; a line with no time has its dashes where the numbers would be */
static void line(Rect *at, const u8 *label, const u8 *name, s32 time, u8 fresh) {
    static const u8 col[8] = { 1, 9, 16, 20, 28, 35, 39, 47 };
    Screen *s = D_80049A00;
    Rect r;
    Col c = D_800D7218;
    s32 k = fresh ? flash : 0, step = (s->h * 0x333) >> 14, x = at->x + ((s->w * 0xF95) >> 16) - 1, y, i;
    if (k > 4) k = 4;
    c.r = mix(c.r, 0xFF, k); c.g = mix(c.g, 0xFF, k); c.b = mix(c.b, 0xFF, k); c.a = mix(c.a, D_800D7238.a, k);
    r.x = at->x + ((s->w * 3) >> 6);
    r.y = at->y + ((s->h * 0x1000) >> 16) + step * row;
    r.w = ((s->w * 0x23D7) >> 15) + WIDER;
    r.h = last ? step + 2 : step;
    if (row & 1) { c.r -= 5; c.g -= 5; c.b -= 5; }      /* every other row a shade darker */
    func_80036394(s->list, &r, &c, 0);
    if (!row) edge(s->list, &r, &c, 0, 0x28);
    if (last) edge(s->list, &r, &c, r.h - 1, -0x28);
    y = at->y + 2 + step * row + ((s->h * 0x1B32) >> 16);
    func_80019DF0(0, label, x, y, &D_800D7214, 0x21);
    if (name) named(name, x + NAMES, y, r.x + r.w - 6 - 53);
    if (time > 0) func_800B7900(time, 7, 7, (at->x << 16) | (0x5160 + WIDER * 128), func_8001515C((y - 1) << 16, s->h << 16), &D_800D7214, 0x24, 0, 0);
    else for (i = 0; i < 8; i++)
        func_80019DF0(7, i == 2 ? ":" : i == 5 ? "." : "-", r.x + r.w - 6 - 53 + col[i], y - 2, &D_800D7238, 0x21);
    row++;
}

void panel(s32 p, Rect *at) {
    u8 who = func_8006E7E0() + p;
    u8 name[4];
    s32 rally = func_8001CAE0() == 3;
    flash = D_800E14AC[p] - 0x77;
    if (flash < 0) flash = 0;
    row = last = 0;
    if (!func_8001CEE4()) {
        GameRec *g;
        s32 mine;
        if (rally) {
            s32 a = func_80020E1C(), b = func_80020E7C();
            g = &((GameStages *)func_8001CB90())->stage[a][b];
            mine = ((OwnStages *)func_8001EF68(who))->stage[a][b].time;
        } else {
            s32 t = func_80020ED8() * 3 + func_80020EE8();
            g = &func_8001CB90()->lap[t];
            mine = func_8001EF68(who)->lap[t].time;
        }
        line(at, func_80034044(0x69), g->name, g->time, D_800E14B0[p]);
        if (!rally) {
            CarRec *r;
            if (!synced) { synced = 1; rec_sync(); }
            r = rec_best(func_80020ED8() * 3 + func_80020EE8(), func_8001EA1C(who));
            name[0] = r->name[0]; name[1] = r->name[1]; name[2] = r->name[2]; name[3] = 0;
            line(at, (const u8 *)"This car", name, r->time, rec_new[p]);
        }
        if (!func_8001E3D4(who)) line(at, func_8001E2B4(who), 0, mine, D_800E14D0[p]);
    }
    last = rally;
    line(at, func_80034044(0x84), D_800E14A0, D_800D71DC, D_800E1470[p]);
    last = 1;
    if (!rally) line(at, func_80034044(0xA5), 0, func_800E8CB0(p, func_800CA0E4(p)), D_800E14CC[p]);
}
