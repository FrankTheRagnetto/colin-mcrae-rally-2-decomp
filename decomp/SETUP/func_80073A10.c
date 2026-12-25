/* menu_shape_picture_opening - Makes a picture open like an old television: first a thin upright line grows in height, then it widens to full size. */
typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } RECT;
typedef struct { s32 t; s32 x4, x8; s32 state; s32 x10; } Anim;
extern Anim D_8007CD80[];
s32 math_mul_fixed(s32, s32);

void menu_shape_picture_opening(s32 arg0, RECT *r) {
    Anim *a = &D_8007CD80[arg0];
    s32 x0, x1, t, d, v;

    if (a->state == 1) {
        v = a->t;
        x0 = r->w / 2 + r->x;
        x1 = x0 + 1;
        x0--;
        if (v < 0x8000) {
            r->x = x0;
            r->w = x1 - x0;
            t = math_mul_fixed(a->t, 0x20000);
            t = math_mul_fixed(t, t);
            d = math_mul_fixed(r->h << 16, t) >> 16;
            d = r->h - d;
            r->y += d / 2;
            r->h -= d;
        } else {
            t = math_mul_fixed(v - 0x8000, 0x20000);
            t = math_mul_fixed(t, t);
            d = math_mul_fixed(r->w << 16, t) >> 16;
            d = r->w - d;
            r->x += d / 2;
            r->w -= d;
        }
    } else if (a->state == 0) {
        r->h = 0;
        r->w = 0;
    }
}
