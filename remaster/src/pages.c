/* pages.c — Arcade, Records (a new line): Drivers (records held, favourite car and track, laps), Cars (one car's best
 * lap on every track) and Maps (one track's best laps, car by car). */
#include "drivers.h"
#include "skins.h"
typedef struct { u8 *text; s16 id; u16 flags; s32 p[3]; } Line;
typedef struct Menu { u8 *text; s16 id; s8 lines, at; struct Menu *up; s32 pC; Line line[21]; } Menu;
extern Menu D_800A1B08;                      /* the Arcade menu */
extern u8 D_80091974[], D_80091978[], D_80091984[], D_80091988[], D_80091990[];    /* colours: bright, dim, bar, column titles */
extern u8 D_80085BC4[], D_80085CC8[];                /* open and move the strip of names at the bottom */
extern u8 D_800862C8[], D_800775F4[];                /* move the main strip; draw a plain list under Arcade */
extern const s32 D_8005B3D4[8];                      /* arcade track -> country */
void func_80046734(Menu *, const u8 *, s16, s32, Menu *, s32, u8, s32, s32);
void func_80046B24(Menu *, s32, s16, void *, s32);
void func_80046D4C(Menu *, const u8 *, s16, Menu *, s32, s32);
void func_800470E4(Menu *, void *, void *, void *, void *);
void func_800470FC(Menu *, s32);
void func_800897E0(void);                    /* the game's page of arcade lap records */
void func_800682A8(void); Menu *func_80089F24(void);
s32 func_8007FADC(Menu *, s32, s32, s32, s32, s32, s32);
s32 func_80067FD0(s32, s32, void *, s32, const u8 *);
void *func_80085354(void); void func_80066CE4(void *, s32); void func_80068620(const void *, s32);
u8 *func_8001BFD8(s32);
void func_80047304(s32);                     /* a menu sound */
void *func_80026D20(s32); s32 func_80027300(void *);         /* a piece of the working memory; given back */
void func_8003408C(void *, s32);             /* a job for when the menus close */
void func_80019B4C(void *to, const void *from, s32 size);
#define TOP 0x5A
#define STEP 0x19
#define ROWS 11

static s32 y, first, track_seen;

/* the game draws every page as 640 x 480 */
static __attribute__((noinline)) s32 X(s32 n) { return D_80049A00->w * n / 640; }
static __attribute__((noinline)) s32 Y(s32 n) { return D_80049A00->h * n / 480; }

static void bar(s32 at, s32 high, void *colour, s32 see) {
    Rect r;
    r.x = X(30); r.y = at; r.w = D_80049A00->w - X(30) * 2; r.h = high;
    func_80036394(D_80049A00->list, &r, colour, see);
}
static void put(s32 font, const void *text, s32 x, void *colour) { func_80019DF0(font, text, X(x), y, colour, 0x12); }
static void number(s32 n, s32 x, void *colour) { func_800264A0(D_80054B6C, "%d", n); put(3, D_80054B6C, x, colour); }
static void title(s32 text, const void *own, s32 x) { put(0, text ? func_80034044(text) : own, x, D_80091990); }

static void top(Menu *m) {
    func_800682A8();
    func_80067FD0(func_8007FADC(m->up, X(24), Y(46) + 6, 0, 1, 0, -1), Y(46) + 6, D_80091974, 1, m->text);
    bar(Y(TOP) - Y(STEP), Y(STEP), D_80091984, 1);
    bar(Y(TOP), 2, D_80091978, 0);
    y = Y(TOP) + Y(19) - Y(STEP);
}
static void next_row(s32 i) {
    y = Y(TOP) + Y(19) + i * Y(STEP);
    bar(Y(TOP) + (i + 1) * Y(STEP), 2, D_80091978, 0);
}
static void tag(const u8 *name, s32 x) {
    u8 t[4];
    t[0] = name[0]; t[1] = name[1]; t[2] = name[2]; t[3] = 0;
    put(1, t, x, D_80091974);
}

static void day(s32 track, s32 car, s32 x) {
    s32 n = RECS->day[track][car];
    func_800264A0(D_80054B6C, n ? "%.2d.%.2d.%.2d" : "-", n & 31, n >> 5 & 15, n >> 9);
    put(n ? 3 : 1, D_80054B6C, x, n ? D_80091974 : D_80091978);
}

static void more(void) { first += ROWS; func_80047304(5); }

static void by_car(Menu *m) {
    CarRec *r = RECS->r[m->at];
    u8 order[CARS];
    u8 hint[96];
    s32 n = 0, i, k;
    rec_sync();
    for (i = 0; i < CARS; i++) {
        if (!r[i].time || rec_best(m->at, i) != &r[i]) continue;       /* a car in several colours has one record */
        for (k = n++; k > 0 && r[order[k - 1]].time > r[i].time; k--) order[k] = order[k - 1];
        order[k] = i;
    }
    if (track_seen != m->at || first >= n) { first = 0; track_seen = m->at; }
    top(m);
    title(0, "Driver", 110); title(0x154, 0, 262); title(0x155, 0, 382); title(0x15D, 0, 460); title(0, "Date", 560);
    for (i = first; i < n && i < first + ROWS; i++) {
        CarRec *c = &r[order[i]];
        s32 t = c->time;
        next_row(i - first);
        number(i + 1, 44, D_80091978);
        tag(c->name, 110);
        for (k = 0; !same_car(k, order[i]); k++) {}      /* one name for all its colours: the first one's, as on the page of the cars */
        put(1, func_8001BFD8(k), 262, D_80091974);
        put(1, c->automatic ? "AT" : "MT", 382, D_80091974);
        func_800264A0(D_80054B6C, "%.2d:%.2d.%.2d", t / 6000, t / 100 % 60, t % 100);
        put(3, D_80054B6C, 460, D_80091974);
        day(m->at, order[i], 560);
    }
    if (!n) { next_row(0); put(1, func_80034044(0x15A), 320, D_80091974); }
    func_80066CE4(func_80085354(), 1);
    if (n > ROWS) func_800264A0(hint, "Left / Right: change map.   $ More cars (%d-%d of %d).   \xA3 Back.", first + 1, i, n);
    else func_800264A0(hint, "Left / Right: change map.   \xA3 Back.");
    func_80068620(hint, 1);
}

static u8 kind[CARS];                        /* line of the page Cars -> car, one a kind */

static void one_car(Menu *m) {
    s32 t;
    rec_sync();
    top(m);
    title(0, "Map", 110); title(0, "Driver", 220); title(0x155, 0, 325); title(0x15D, 0, 430); title(0, "Date", 545);
    for (t = 0; t < TRACKS; t++) {
        CarRec *c = rec_best(t, kind[m->at]);
        s32 v = c->time;
        next_row(t);
        put(1, func_80034044(D_8005B3D4[t] + 0x27), 110, D_80091978);
        if (!v) { put(1, "-", 220, D_80091978); put(1, "-", 325, D_80091978); put(1, "-", 430, D_80091978); put(1, "-", 545, D_80091978); continue; }
        tag(c->name, 220);
        put(1, c->automatic ? "AT" : "MT", 325, D_80091974);
        func_800264A0(D_80054B6C, "%.2d:%.2d.%.2d", v / 6000, v / 100 % 60, v % 100);
        put(3, D_80054B6C, 430, D_80091974);
        day(t, c - RECS->r[t], 545);
    }
    func_80066CE4(func_80085354(), 1);
    func_80068620("Left / Right: change car.   \xA3 Back.", 1);
}

static s32 most(u16 *n, s32 count) {
    s32 i, best = 0;
    for (i = 1; i < count; i++) if (n[i] > n[best]) best = i;
    return best;
}
/* one of the 8 x 21 records, counted along the table: is it its car's best in any colour? */
static s32 is_best(s32 i) { return RECS->r[0][i].time && rec_best(i / CARS, i % CARS) == &RECS->r[0][i]; }
/* the car driven most, all its colours together */
static s32 favorite(u16 *laps) {
    u16 n[CARS];
    s32 i, k;
    for (i = 0; i < CARS; i++) for (n[i] = k = 0; k < CARS; k++) if (same_car(i, k)) n[i] += laps[k];
    return most(n, CARS);
}

typedef struct { const u8 *name; s16 records; Laps *laps; } Driver;
static Driver d[DRIVERS];
static s32 known;

static Driver *who(const u8 *a) {
    s32 i;
    for (i = 0; i < known; i++) if (d[i].name[0] == a[0] && d[i].name[1] == a[1] && d[i].name[2] == a[2]) return &d[i];
    if (known == DRIVERS) return 0;
    d[known].name = a; d[known].records = 0; d[known].laps = 0;
    return &d[known++];
}

static void drivers(Menu *m) {
    Driver x, *p;
    s32 i, k, c, laps;
    known = 0;
    rec_sync();
    for (i = 0; i < TRACKS * CARS; i++) if (is_best(i) && (p = who(RECS->r[0][i].name))) p->records++;
    for (i = 0; i < DRIVERS; i++) if (RECS->laps[i].name[0] && (p = who(RECS->laps[i].name))) p->laps = &RECS->laps[i];
    for (i = 1; i < known; i++) {
        x = d[i];
        for (k = i; k > 0 && d[k - 1].records < x.records; k--) d[k] = d[k - 1];
        d[k] = x;
    }
    top(m);
    title(0, "Driver", 110); title(0, "Records", 188); title(0, "Favorite Car", 308); title(0, "Favorite Map", 462); title(0, "Laps", 565);
    for (i = 0; i < known && i < ROWS; i++) {
        Laps *l = d[i].laps;
        next_row(i);
        number(i + 1, 44, D_80091978);
        tag(d[i].name, 110);
        number(d[i].records, 188, D_80091974);
        for (laps = c = 0; l && c < CARS; c++) laps += l->car[c];
        put(1, laps ? func_8001BFD8(favorite(l->car)) : (const u8 *)"-", 308, D_80091974);
        put(1, laps ? func_80034044(D_8005B3D4[most(l->track, TRACKS)] + 0x27) : (const u8 *)"-", 462, D_80091974);
        number(laps, 565, D_80091974);
    }
    if (!known) { next_row(0); put(1, func_80034044(0x15A), 320, D_80091974); }
    func_80068620("Records: best lap of a car on a map.   \xA3 Back.", 1);
}

static u32 room[4][0x1D0 / 4];               /* our pages: Records and its three */
#define PAGE(n) ((Menu *)room[n])

static void page(s32 n, const u8 *name, void *draw, s32 strip) {
    func_800470E4(PAGE(n), strip ? D_80085BC4 : 0, strip ? D_80085CC8 : 0, draw, 0);
    func_800470FC(PAGE(n), 0);
    func_80046D4C(PAGE(0), name, -1, PAGE(n), 0, -1);
}

static void rec_back(void);
/* in the place of the call that builds the arcade lap records page */
void pages(void) {
    static const u8 names[4][8] = { "Records", "Drivers", "Cars", "Maps" };
    s32 i, n;
    rec_back();
    func_800897E0();
    for (i = 0; i < 4; i++) func_80046734(PAGE(i), names[i], -1, 0, i ? PAGE(0) : &D_800A1B08, 0, 1, 0, i == 0);
    func_80046B24(PAGE(1), 0, -1, 0, -1);
    for (i = n = 0; i < CARS; i++) {
        if (n && same_car(kind[n - 1], i)) continue;
        kind[n++] = i;
        func_80046B24(PAGE(2), 0, 0x98 + i, 0, -1);
    }
    for (i = 0; i < TRACKS; i++) func_80046B24(PAGE(3), 0, D_8005B3D4[i] + 0x27, more, -1);
    page(1, names[1], drivers, 0);
    page(2, names[2], one_car, 1);
    page(3, names[3], by_car, 1);
    func_800470E4(PAGE(0), 0, D_800862C8, D_800775F4, 0);
    func_800470FC(PAGE(0), 0);
    func_80046D4C(&D_800A1B08, names[0], -1, PAGE(0), 0, -1);
}

#include "pilots.c"
#include "cars.c"
