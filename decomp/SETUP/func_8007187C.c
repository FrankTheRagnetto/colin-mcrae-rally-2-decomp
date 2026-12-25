/* menu_draw_map_box_outline - Draws the thin outline of a box, and when asked cuts it off at the edges of the map window. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p0; s16 w, h; u8 pad[0x30]; u8 env[4]; } Scr;
typedef struct { s32 x, y; } P;
typedef struct { s32 p0; Rect r; } Win;
extern Scr *D_80049A00;
extern Win D_8007C928;
void gfx_draw_color_box(u8 *, Rect *, s32, s32);
#define DRAW gfx_draw_color_box(D_80049A00->env, &r, col, 0)

void menu_draw_map_box_outline(Rect *a, s32 col, u8 clip) {
    Rect r, box;
    P p[4];
    u8 out[4];
    s32 i, x0, x1, y0, y1;

    if (clip) {
{ s32 qx, qw, qy, qh; qx = D_8007C928.r.x * D_80049A00->w / 640; qy = D_8007C928.r.y * D_80049A00->h; x1 = D_8007C928.r.w * D_80049A00->w / 640; y1 = D_8007C928.r.h * D_80049A00->h / 480; qy /= 480; x0 = qx; x1 += x0; y0 = qy - 10; y1 += y0;         p[0].x = a->x;
        p[0].y = a->y;
        p[1].x = a->x + a->w;
        p[1].y = a->y;
        p[2].x = a->x + a->w;
        p[2].y = a->y + a->h;
        p[3].x = a->x;
        p[3].y = a->y + a->h;
 }
        for (i = 0; i < 4; i++) {
            out[i] = 0;
            if (p[i].x < x0) {
                p[i].x = x0;
                out[i] = 1;
            } else if (p[i].x > x1) {
                p[i].x = x1;
                out[i] = 1;
            }
            if (p[i].y < y0) {
                p[i].y = y0;
                out[i] = 1;
            } else if (p[i].y > y1) {
                p[i].y = y1;
                out[i] = 1;
            }
        }
        box.x = p[0].x;
        box.y = p[0].y;
        box.w = p[1].x - p[0].x;
        box.h = p[2].y - p[1].y;
        r.x = box.x;
        r.y = box.y;
        r.w = box.w;
        r.h = 1;
        if (out[0] == 0 || out[1] == 0) DRAW;
        r.y += box.h;
        if (out[2] == 0 || out[3] == 0) DRAW;
        r.x = box.x;
        r.y = box.y;
        r.w = 1;
        r.h = box.h;
        if (out[0] == 0 || out[3] == 0) DRAW;
        r.x += box.w - 1;
        if (out[1] == 0 || out[2] == 0) DRAW;
    } else {
        r.x = a->x;
        r.y = a->y;
        r.w = a->w;
        r.h = 1;
        DRAW;
        r.y += a->h;
        DRAW;
        r.x = a->x;
        r.y = a->y;
        r.w = 1;
        r.h = a->h;
        DRAW;
        r.x += a->w - 1;
        DRAW;
    }
}
