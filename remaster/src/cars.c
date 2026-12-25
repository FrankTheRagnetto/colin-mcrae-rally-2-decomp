/* cars.c — the page where a car is chosen (rally and arcade): one line a car, up and down change its colour, and the
 * real model turns in front of its technical drawing. The menus already draw an empty 3D scene at every picture: the
 * car's own file (the one of the service area) is read from the disc and put in it. Included by pages.c. */
#include "skins.h"
typedef struct { s32 x, y, z; } Vec;
typedef struct { s16 x, y, z, w; } Turn;
typedef struct Node { struct Node *all, *next; s32 p8, pC; struct Model *model; } Node;
typedef struct Model { u8 p[0x18]; u16 first, n; void *tri; s16 *corner; } Model;
typedef struct { s32 pos, goal, n, wide[21], gap, cur, prev; u32 t; Menu *m; } Strip;
extern s32 D_8009B530[];                     /* line -> car */
extern u8 D_8009B588;                        /* players still to choose */
extern Strip D_8009B078;
extern u32 D_8004BC84;                       /* buttons just pressed */
extern Node *D_80090E80;                     /* the menus' 3D scene */
extern const s32 D_80049160[CARS];           /* car -> base model */
extern u8 *D_800491CC[CARS];                 /* car -> name of its files */
extern u8 *D_80049A04;
u8 func_8001CAC8(void); s32 func_8001D5A8(s32, s32, s32);
void func_8008CDE0(s32); void func_800262DC(u8 *); u8 *func_800342C0(u8 *, const u8 *);
void func_80036548(void *, s32, s32, const Col *, s32); s32 func_80036570(void *, s32);
void *func_80026D20(s32); void func_800270E0(void *, s32); s32 func_80027300(void *);
s32 func_80025B34(const u8 *, void *); s32 func_800259A4(void); void func_80025F74(void);
u8 *func_8001BE44(void); void func_8003408C(void *, s32); void func_8008D39C(void);
Node *func_8003166C(void *, Node *, s32); Node *func_8002DE58(Node *, s32); void func_8002DD04(Node *);
Node *func_8002CF50(Node *); void func_8002DB1C(Node *, const Turn *); void func_8002DC18(Node *, const Vec *);
s32 func_8003C308(s32, s32, s32, s32, const Vec *, const Turn *, Node *); void func_8003C5C8(const Col *); void func_8003C6E4(s32);
void func_8001BA2C(Node *, s32); void func_8001BBDC(Node *, s32); void func_8002E03C(Node *, s32); void func_8002DFE8(Node *, s32);
void func_8002E090(Node *, s32); void func_8002E3A0(Node *, s32); s32 func_8002C808(void *); s32 func_8002C478(Node *, void *, void *, s32);
void func_80068620(const void *, s32);
extern u8 panda_front[], panda_rear[];       /* the Panda's own drawings: tools/disco.py puts them where the badges were */
s32 VSync(s32);
void func_8004760C(s32);
#define FAR 1                                /* the layer drawn before anything else */
#define FILE_ROOM 0x22000                    /* the longest car file, in whole sectors */
#define MOVE_X 128                           /* the paint goes from (640,0) to (768,256), empty in the menus */
#define MOVE_Y 256

static s32 car, skin, still;                 /* what the page shows, and for how many pictures */
static s32 shown = -1, shown_skin, coming = -1, coming_skin, drawn = -1;
static u8 *file, *next_file;                 /* the car on screen; the one being read */
static Node *stand, *model;
static s32 angle, light, asked;
static u8 liked[CARS];                       /* the last colour looked at, by first car of the kind (+1) */

static s32 player(void) { return func_8001CAC8() - 1 - D_8009B588; }
static s32 has(s32 c) { return func_8001D5A8(player(), c, 1) & 0xFF; }

/* the page opens: in the place of FRONTEND/80082598 (rally) and 8008A060 (arcade) */
void cars_open(Menu *m) {
    s32 i, k, n = 0, now = func_8001EA1C(player());
    func_8008CDE0(player());
    D_8009B078.m = m;
    m->at = 0;
    for (i = 0; i < CARS; i++) {
        s32 line = -1, first = i;
        if (!has(i)) continue;
        for (k = 0; k < n; k++) if (same_car(D_8009B530[k], i)) { line = k; first = D_8009B530[k]; }
        if (line < 0) {
            line = n++;
            D_8009B530[line] = i;
            m->line[line].id = 0x98 + i;
        }
        if (liked[first] == i + 1 || i == now) D_8009B530[line] = i;
        if (i == now) m->at = line;
    }
    if (n && same_car(D_8009B530[m->at], now) && has(now)) D_8009B530[m->at] = now;
    m->lines = n;
    D_8009B078.pos = D_8009B078.goal = 0;
    D_8009B078.cur = D_8009B078.prev = m->at;
    D_8009B078.gap = D_80049A00->w * 24 / 640;
    D_8009B078.n = n;
    for (i = 0; i < n; i++) {
        func_800342C0(D_80054B6C, func_80034044(m->line[i].id));
        func_800262DC(D_80054B6C);
        D_8009B078.wide[i] = func_80019CAC(2, D_80054B6C);
    }
    skin = skin_of(func_8001E2B4(player()));
    car = -1;
}

/* ---- the model ---- */
static void drop(void) {
    if (model) func_8002DD04(model);
    if (file) func_80027300(file);
    model = 0; file = 0; shown = -1;
}
static s32 closing(void) {                   /* the menus close: the scene frees its own things, the files are ours */
    if (coming >= 0) func_80025F74();
    if (file) func_80027300(file);
    if (next_file) func_80027300(next_file);
    file = next_file = 0; model = stand = 0; shown = coming = drawn = -1; light = 0;
    return 1;
}
static void ask(void) {
    static const u8 folder[] = "%s\\cars%d\\%sC1.bfl", loose[] = "%s\\%sC1.bfl";
    u8 name[48];
    func_8003408C(closing, 0);
    if (car < 20) func_800264A0(name, folder, func_8001BE44(), car / 5 + 1, D_800491CC[car]);
    else func_800264A0(name, loose, func_8001BE44(), D_800491CC[car]);
    next_file = func_80026D20(FILE_ROOM);
    music_goes_on = VSync(-1);
    func_80025B34(name, next_file);
    coming = car; coming_skin = skin;
}
static u8 *item(u8 *f, s32 n) {              /* piece n of a pack: its length sits just before it */
    while (n--) f += 4 + *(s32 *)f;
    return f + 4;
}
static void paint(u8 *tim) {                 /* a picture without its own colour table, moved to the empty place */
    s16 *at = (s16 *)(tim + 12);
    at[0] += MOVE_X; at[1] += MOVE_Y;
    func_80036570(tim, 0x400);
}
static void nudge(s32 part, s32 by) { Node *n = func_8002DE58(model, part); if (n) func_8001BA2C(n, by); }

static void arrived(void) {
    static const Vec from = { 50 << 16, 75 << 16, -(75 << 16) }, origin = { 0, 0, 0 };
    static const Turn aim = { 0, -32768, -32768, 0 };
    static const Col white = { 255, 255, 255, 255 };
    static const u8 both[] = { 9, 11, 12 };
    u8 *data;
    u16 *tex;
    s16 *last = 0;
    s32 i, k, n;
    drop();
    file = next_file; next_file = 0;
    shown = coming; shown_skin = coming_skin; coming = -1;
    data = item(file, 1);
    paint(item(file, 5));
    if (shown == PANDA && shown_skin && *(s32 *)(item(file, 11) - 4)) paint(item(file, 11));
    func_800270E0(file, data - file + *(s32 *)(data - 4));
    tex = (u16 *)(data + 0x18);
    n = *(u16 *)data;
    for (i = 0; i < n; i++) {
        tex[2 * i] = (tex[2 * i] + MOVE_X / 64) | 0x10;
        tex[2 * i + 1] += (MOVE_Y << 6) + MOVE_X / 16;
    }
    if (!stand) {
        stand = func_8002CF50(D_80090E80);
        light = func_8003C308(0, 0x9999, 0x9999, 0x9999, &from, &aim, D_80090E80);
    }
    func_8004760C(0);                        /* no reflections: their picture belongs to the race */
    func_8003C6E4(0x4000);
    func_8003C5C8(&white);
    model = func_8003166C(data, stand, 4);
    func_8002DC18(model, &origin);
    if (func_8002DE58(model, 7)) for (i = 9; i < 21; i++) tex[2 * i + 1] = tex[2 * (9 + (i - 9) / 4 * 4) + 1];       /* whole glass */
    nudge(1, 1); nudge(2, 1); nudge(5, 1); nudge(6, 4); nudge(9, 1); nudge(10, 1); nudge(14, -1);
    { Node *lamps = func_8002DE58(model, 14), *glass = func_8002DE58(model, 6), *p;
      if (lamps) { func_8002E03C(lamps, 0xFF); func_8001BBDC(lamps, 1); }
      if (glass) func_8002E03C(glass, 0x80);
      for (i = 0; i < 3; i++) if ((p = func_8002DE58(model, both[i]))) func_8002DFE8(p, 1); }
    for (i = 1; i < 15; i++) {               /* the directions of the surface, from the file's bytes to what the drawing wants */
        Node *p = func_8002DE58(model, i);
        s16 *c;
        if (!p || !p->model || (c = p->model->corner) == last) continue;
        last = c;
        for (k = func_8002C808(&p->model->first); k > 0; k--, c += 6) {
            s8 *b = (s8 *)(c + 3);
            s32 x = b[0], y = b[1], z = b[2];
            c[3] = z * 32; c[4] = x * 32; c[5] = y * 32;
        }
    }
    func_8008D39C();                         /* the music goes on from where it was */
}

/* once a picture, in the place of the call that draws the menus' scene. The game's stack is the 1 KB of fast memory:
 * a whole car on a stand goes too deep for it (the game stopped), so all this runs on a stack of its own. */
u32 deep[512];
__asm__(
    ".set noreorder\n.globl cars_scene\ncars_scene:\n lui $t0, %hi(deep + 2016)\n addiu $t0, $t0, %lo(deep + 2016)\n"
    "sw $sp, 20($t0)\n sw $ra, 24($t0)\n jal scene\n move $sp, $t0\n lw $ra, 24($sp)\n lw $sp, 20($sp)\n jr $ra\n nop\n.set reorder\n");
s32 scene(Node *world, void *eye, void *view, s32 n) {
    static const Vec place = { -(s32)(0.72 * 65536), -(s32)(0.35 * 65536), -(s32)(14.6 * 65536) };
    static const Turn tilt = { 100, 0, 0, 0 };
    Turn t = { 0, 0, 0, 0 };
    if (coming >= 0 && !(func_800259A4() & 0xFF)) arrived();
    if (asked && coming < 0 && still > 8 && (shown != car || shown_skin != skin)) ask();
    if (model) {
        angle = (angle + 12) & 0xFFF;
        t.y = angle;
        func_8002DC18(stand, &place);
        func_8002DB1C(stand, &tilt);
        func_8002DB1C(model, &t);
        func_8002E3A0(model, asked && same_car(shown, car) ? 0xFF : 0);
    }
    asked = 0;
    return func_8002C478(world, eye, view, n);
}

/* ---- the page ---- */
static s32 colours(s32 step) {               /* how many this driver has of this car; the one shown goes on by step */
    s32 i, n = 0, at = 0, list[8];
    for (i = 0; i < CARS && n < 8; i++) if (same_car(i, car) && has(i)) { if (i == car) at = n; list[n++] = i; }
    if (car == PANDA) { n = 2; at = skin; }
    if (step && n > 1) {
        at = (at + step + n) % n;
        if (car == PANDA) { skin = at; skin_set(func_8001E2B4(player()), at); }
        else {
            for (i = 0; i < CARS; i++) if (same_car(i, car) && has(i)) { liked[i] = list[at] + 1; break; }
            car = D_8009B530[D_8009B078.m->at] = list[at];
        }
        still = 0;
        func_80047304(5);
    }
    return n << 8 | at;
}

/* in the place of the three calls that draw the page's pictures: the two drawings; the badge is now the colours */
void cars_art(void *picture, s32 x, s32 y, const Col *colour, s32 z) {
    if (x == 0x38) {
        s32 now = D_8009B530[D_8009B078.m->at];
        if (now != car) { car = now; still = 0; }
        if (D_8004BC84 & 0x50) { colours(D_8004BC84 & 0x40 ? 1 : -1); D_8004BC84 = 0; }
        asked = 1; still++;
        if ((car == PANDA) != (drawn == PANDA)) {
            if (car == PANDA) { func_80036570(panda_front, 0x400); func_80036570(panda_rear, 0x400); }
            drawn = car;
        }
    }
    if (x == 0x1F4) {
        s32 c = colours(0), i;
        Rect r = { X(x), Y(0xD0), 8, 8 };
        if (c >> 8 < 2) return;
        for (i = 0; i < c >> 8; i++, r.x += 10) func_80036394(D_80049A00->list, &r, i == (c & 0xFF) ? D_80091974 : D_80091978, 0);
        func_80019DF0(1, "Color", 0x262, 0xC8, D_80091978, 0x14);
        return;
    }
    func_80036548(picture, x, y, colour, FAR);
}
/* the bars and the driven wheels: the Panda pulls, weighs and grips like the 205 Turbo 16 (base model 11) */
void func_8006E46C(s32, s32 *, s32 *, s32 *);
void cars_figures(s32 model, s32 *pull, s32 *weight, s32 *wheels) { func_8006E46C(car == PANDA ? 11 : model, pull, weight, wheels); }
void cars_hint(const void *text, s32 a) {
    func_80068620(colours(0) >> 8 > 1 ? "Up / Down: change color.   \xA3 Back." : text, a);
}
