/* shared.c — what the race screen's pieces have in common, in the place of GAME/800CB964 (0x1C0 bytes), which nobody
 * calls. NOT in corner.c: a rally uses the memory above 800E7330 for its own data, arcade code and all. */
#include "game.h"

static u8 shade(s32 v) { return v < 0 ? 0 : v > 255 ? 255 : v; }

/* a thin line of a box, in its colour or lighter or darker, `down` points under its top */
void edge(void *list, const Rect *box, const Col *colour, s32 down, s32 more) {
    Rect r = { box->x, box->y + down, box->w, 1 };
    Col c = { shade(colour->r + more), shade(colour->g + more), shade(colour->b + more), colour->a };
    func_80036394(list, &r, &c, 0);
}

/* a box with a light line on top and a dark one below: it gives it depth */
void boxed(void *list, Rect *box, const Col *colour, s32 see) {
    func_80036394(list, box, colour, see);
    edge(list, box, colour, 0, 0x28);
    edge(list, box, colour, box->h - 1, -0x28);
}

/* the loading page: a driver's three letters stay clear of the time after them */
void loading(s32 font, const u8 *text, s32 x, s32 y, const Col *colour, s32 align) {
    ((void (*)(s32, const u8 *, s32, s32, const Col *, s32))func_80019DF0)(font, text, text[3] ? x : x - 5, y, colour, align);
}
