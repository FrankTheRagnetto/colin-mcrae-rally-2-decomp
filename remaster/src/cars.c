/* cars.c — the page where a car is chosen (rally and arcade): one line a car, up and down change its colour, and the
 * real model turns in front of its technical drawing. The menus already draw an empty 3D scene at every picture: the
 * car goes in it. Every car is already in memory, packed (tools/pagina.py, src/unpack.c): nothing is read from the disc
 * and the music goes on. Two cars are kept ready: the one on screen and the one the next press will most likely ask for.
 * Included by pages.c. */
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
extern u8 *D_80049A04;
u8 func_8001CAC8(void); s32 func_8001D5A8(s32, s32, s32);
void func_8008CDE0(s32); void func_800262DC(u8 *); u8 *func_800342C0(u8 *, const u8 *);
void func_80036548(void *, s32, s32, const Col *, s32); s32 func_80036570(void *, s32);
Node *func_8003166C(void *, Node *, s32); Node *func_8002DE58(Node *, s32); void func_8002DD04(Node *);
Node *func_8002CF50(Node *); void func_8002DB1C(Node *, const Turn *); void func_8002DC18(Node *, const Vec *);
s32 func_8003C308(s32, s32, s32, s32, const Vec *, const Turn *, Node *); void func_8003C5C8(const Col *); void func_8003C6E4(s32);
void func_8001BA2C(Node *, s32); void func_8001BBDC(Node *, s32); void func_8002E03C(Node *, s32); void func_8002DFE8(Node *, s32);
void func_8002E090(Node *, s32); void func_8002E3A0(Node *, s32); s32 func_8002C808(void *); s32 func_8002C478(Node *, void *, void *, s32);
void func_8004760C(s32);
#define FAR 1                                /* the layer drawn before anything else */
#define PAINT_X 768                          /* the paints of the two cars: 128 x 255 each, side by side, empty in the menus */
#define PAINT_Y 256
#define MODEL_ROOM 0x7000                    /* tools/pagina.py */
#define PAINT_ROOM 65300
#define DRAWING_ROOM 22064
#define YELLOW 21                            /* what can be shown: the 21 cars, and the yellow Panda */
#define DRAWINGS 13                          /* of the base models; the Panda has its own, after them */
typedef struct { const u8 *model, *paint, *paint_under, *model_under; } Packed;      /* under: what this one is a difference from, or 0 */
extern const Packed packed_cars[22];
extern const u8 *const packed_drawings[14][2];
void work_start(void (*)(void)); void work_stop(void); void work_rest(void); s32 work_on(s32 lines); void inflate(const u8 *, u8 *);

typedef struct { s32 what, ready; u8 *data; Node *model; } Slot;
static Slot slot[2];
static Slot *doing;                          /* the one being prepared */
static u8 *paint_room, *under_room;
static u8 *drawing;                          /* of the car last prepared: the one on screen has its own in picture memory already */
static s32 car, skin;                        /* what the page shows */
static s32 drawn = -1;                       /* whose drawings are in picture memory */
static s32 way = 1, by_colour;               /* the last press: where the next one will probably go */
static Node *stand;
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
static s32 closing(void) {                   /* the menus close: the scene frees its own things, the rooms are ours */
    s32 i;
    work_stop();
    doing = 0;
    for (i = 0; i < 2; i++) { func_80027300(slot[i].data); slot[i].data = 0; slot[i].model = 0; slot[i].what = -1; }
    func_80027300(paint_room);
    paint_room = 0; stand = 0; drawn = -1; light = 0;
    return 1;
}
static void rooms(void) {
    s32 i;
    func_8003408C(closing, 0);
    for (i = 0; i < 2; i++) {
        slot[i].data = func_80026D20(MODEL_ROOM);
        slot[i].what = -1;
    }
    paint_room = func_80026D20(2 * ((PAINT_ROOM + 3) & ~3) + 2 * DRAWING_ROOM);
    under_room = paint_room + ((PAINT_ROOM + 3) & ~3);
    drawing = under_room + ((PAINT_ROOM + 3) & ~3);
}
static void nudge(Node *model, s32 part, s32 by) { Node *n = func_8002DE58(model, part); if (n) func_8001BA2C(n, by); }

static void both_of(const u8 *it, const u8 *under, u8 *to, s32 size) {
    s32 i;
    inflate(it, to);
    if (!under) return;
    inflate(under, under_room);
    for (i = 0; i < (size + 3) / 4; i++) { ((u32 *)to)[i] ^= ((u32 *)under_room)[i]; if (!(i & 255)) work_rest(); }
}

/* the job: all that slot `doing` needs, on the stack of src/unpack.c */
static void prepare(void) {
    static const Vec from = { 50 << 16, 75 << 16, -(75 << 16) }, origin = { 0, 0, 0 };
    static const Turn aim = { 0, -32768, -32768, 0 };
    static const Col white = { 255, 255, 255, 255 };
    static const u8 both[] = { 9, 11, 12 };
    Slot *s = doing;
    const Packed *p = &packed_cars[s->what];
    s32 one = s->what == YELLOW || s->what == PANDA ? DRAWINGS : D_80049160[s->what], beside = s == slot ? 0 : 128;
    u16 *tex = (u16 *)(s->data + 0x18);
    Node *model;
    s16 *last = 0;
    s32 i, k, n;
    inflate(packed_drawings[one][0], drawing);
    inflate(packed_drawings[one][1], drawing + DRAWING_ROOM);
    both_of(p->model, p->model_under, s->data, MODEL_ROOM);
    both_of(p->paint, p->paint_under, paint_room, PAINT_ROOM);
    ((s16 *)paint_room)[6] = PAINT_X + beside;
    ((s16 *)paint_room)[7] = PAINT_Y;
    func_80036570(paint_room, 0x400);
    n = *(u16 *)s->data;
    for (i = 0; i < n; i++) {
        tex[2 * i] = (tex[2 * i] + (PAINT_X + beside - 640) / 64) | 0x10;
        tex[2 * i + 1] += (PAINT_Y << 6) + (PAINT_X + beside - 640) / 16;
    }
    if (!stand) {
        stand = func_8002CF50(D_80090E80);
        light = func_8003C308(0, 0x9999, 0x9999, 0x9999, &from, &aim, D_80090E80);
    }
    func_8004760C(0);                        /* no reflections: their picture belongs to the race */
    func_8003C6E4(0x4000);
    func_8003C5C8(&white);
    model = func_8003166C(s->data, stand, 4);        /* it waits for the paint to be in picture memory */
    func_8002E3A0(model, 0);
    func_8002DC18(model, &origin);
    if (func_8002DE58(model, 7)) for (i = 9; i < 21; i++) tex[2 * i + 1] = tex[2 * (9 + (i - 9) / 4 * 4) + 1];       /* whole glass */
    nudge(model, 1, 1); nudge(model, 2, 1); nudge(model, 5, 1); nudge(model, 6, 4); nudge(model, 9, 1); nudge(model, 10, 1); nudge(model, 14, -1);
    { Node *lamps = func_8002DE58(model, 14), *glass = func_8002DE58(model, 6), *q;
      if (lamps) { func_8002E03C(lamps, 0xFF); func_8001BBDC(lamps, 1); }
      if (glass) func_8002E03C(glass, 0x80);
      for (i = 0; i < 3; i++) if ((q = func_8002DE58(model, both[i]))) func_8002DFE8(q, 1); }
    for (i = 1; i < 15; i++) {               /* the directions of the surface, from the file's bytes to what the drawing wants */
        Node *q = func_8002DE58(model, i);
        s16 *c;
        if (!q || !q->model || (c = q->model->corner) == last) continue;
        last = c;
        for (k = func_8002C808(&q->model->first); k > 0; k--, c += 6) {
            s8 *b = (s8 *)(c + 3);
            s32 x = b[0], y = b[1], z = b[2];
            c[3] = z * 32; c[4] = x * 32; c[5] = y * 32;
        }
    }
    s->model = model;
    s->ready = 1;
    doing = 0;
}
static Slot *kept(s32 what) { return slot[0].what == what ? &slot[0] : slot[1].what == what ? &slot[1] : 0; }
static void begin(Slot *s, s32 what) {
    if (s->model) { func_8002DD04(s->model); s->model = 0; }
    s->what = what; s->ready = 0;
    doing = s;
    work_start(prepare);
}
static s32 guess(void);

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
    books_on();
    if (asked) {
        s32 what = car == PANDA && skin ? YELLOW : car;
        Slot *s;
        if (!paint_room) rooms();
        s = kept(what);
        if (!s) { s = doing ? doing : slot[0].what == drawn ? &slot[1] : &slot[0]; begin(s, what); }
        if (!s->ready) work_on(170);         /* screen lines, of 262: the page still draws 60 pictures a second */
        if (s->ready) {
            if (drawn != what) { func_80036570(drawing, 0x400); func_80036570(drawing + DRAWING_ROOM, 0x400); drawn = what; }
            if (!doing && !kept(what = guess())) begin(s == slot ? &slot[1] : &slot[0], what);
            else work_on(60);
        } else {                             /* another colour of the same car: the old one turns until the new one is ready */
            Slot *old = kept(drawn);
            if (old && old->ready && same_car(drawn == YELLOW ? PANDA : drawn, car)) s = old;
        }
        angle = (angle + 12) & 0xFFF;
        t.y = angle;
        func_8002E3A0(slot[0].model, s == &slot[0] && s->ready ? 0xFF : 0);
        func_8002E3A0(slot[1].model, s == &slot[1] && s->ready ? 0xFF : 0);
        if (s->ready) {
            func_8002DC18(stand, &place);
            func_8002DB1C(stand, &tilt);
            func_8002DB1C(s->model, &t);
        }
    } else if (paint_room) { func_8002E3A0(slot[0].model, 0); func_8002E3A0(slot[1].model, 0); }
    asked = 0;
    return func_8002C478(world, eye, view, n);
}

/* ---- the page ---- */
static u8 lit[2];                            /* the arrow just pressed */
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
        by_colour = 1; way = step;
        lit[step > 0] = 12;
        func_80047304(5);
    }
    return n << 8 | at;
}
static s32 guess(void) {                     /* what the next press will probably ask for: the same way again */
    s32 n = D_8009B078.m->lines, at = D_8009B078.m->at, list[8], k = 0, i, c;
    if (by_colour) {
        if (car == PANDA) return skin ? PANDA : YELLOW;
        for (i = 0; i < CARS && k < 8; i++) if (same_car(i, car) && has(i)) { if (i == car) at = k; list[k++] = i; }
        return list[(at + way + k) % k];
    }
    c = D_8009B530[(at + way + n) % n];
    return c == PANDA && skin ? YELLOW : c;
}

/* more than one colour: an arrow above and one below the car's name, in the strip; the one just pressed jumps out */
static void arrows(void) {
    s32 i, k, middle = X(102) + D_8009B078.pos + D_8009B078.wide[D_8009B078.m->at] / 2;
    for (i = 0; i < 2; i++) {
        s32 out = lit[i] ? 3 : 0;
        if (lit[i]) lit[i]--;
        for (k = 0; k < 7; k++) {            /* a triangle, line by line */
            Rect r = { middle - k - 1, i ? Y(427) + out - k : Y(374) - out + k, 2 * k + 2, 1 };
            func_80036394(D_80049A00->list, &r, (const Col *)D_80091974, 0);
        }
    }
}

/* in the place of the three calls that draw the page's pictures: the two drawings; the badge is now the colours */
void cars_art(void *picture, s32 x, s32 y, const Col *colour, s32 z) {
    if (x == 0x38) {
        s32 now = D_8009B530[D_8009B078.m->at];
        if (D_8004BC84 & 0xA0) { by_colour = 0; way = D_8004BC84 & 0x20 ? 1 : -1; }
        car = now;
        if (D_8004BC84 & 0x50) { colours(D_8004BC84 & 0x40 ? 1 : -1); D_8004BC84 = 0; }
        asked = 1;
        if (drawn < 0) return;
    }
    if (x == 0x1F4) {
        s32 c = colours(0), i;
        Rect r = { X(x), Y(0xD0), 8, 8 };
        if (c >> 8 < 2) return;
        arrows();
        for (i = 0; i < c >> 8; i++, r.x += 10) func_80036394(D_80049A00->list, &r, i == (c & 0xFF) ? D_80091974 : D_80091978, 0);
        func_80019DF0(1, "Color", 0x262, 0xC8, D_80091978, 0x14);
        return;
    }
    func_80036548(picture, x, y, colour, FAR);
}
/* the bars and the driven wheels: the Panda pulls, weighs and grips like the 205 Turbo 16 (base model 11) */
void func_8006E46C(s32, s32 *, s32 *, s32 *);
void cars_figures(s32 model, s32 *pull, s32 *weight, s32 *wheels) { func_8006E46C(car == PANDA ? 11 : model, pull, weight, wheels); }
