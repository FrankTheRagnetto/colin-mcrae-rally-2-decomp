/* menu_slide_title - Makes the big menu title slide sideways to the newly chosen entry, taking the shorter way round the list. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 p0; s16 id; s8 n, sel; s32 p8; s32 flags; } Menu;
typedef struct { s32 pos, goal, n; s32 h[21]; s32 gap, cur, prev; u32 t; Menu *m; } Roll;
extern s32 D_80098828, D_8009882C;
extern u32 D_8009AF54;
u32 menu_get_clock(void);
Menu *menu_get_main_page(void);

void menu_slide_title(Roll *r) {
    Menu *m = r->m;
    s32 i, k, dn, up;

    if (m->sel != r->cur) {
        if (r->cur != -1) {
            if (m == menu_get_main_page()) {
                D_8009AF54 = menu_get_clock();
                D_80098828 = D_8009882C;
                D_8009882C = m->sel;
            }
            if (r->cur < m->sel) {
                up = m->sel - r->cur;
                dn = r->cur + (m->n - m->sel);
            } else {
                dn = r->cur - m->sel;
                up = m->sel + (m->n - r->cur);
            }
            if (dn < up) {
                for (i = 1; i < dn + 1; i++) {
                    k = r->cur - i;
                    if (k < 0) k += r->n;
                    r->pos -= r->gap + r->h[k];
                }
            } else if (up < dn) {
                for (i = 0; i < up; i++) {
                    k = r->cur + i;
                    if (k >= r->n) k -= r->n;
                    r->pos += r->gap + r->h[k];
                }
            } else if (m->flags & 0x1000000) {
                k = r->cur - 1;
                if (k < 0) k += r->n;
                r->pos -= r->gap + r->h[k];
            } else {
                k = r->cur;
                if (k >= r->n) k -= r->n;
                r->pos += r->gap + r->h[k];
            }
            r->goal = r->pos;
        }
        r->t = menu_get_clock();
        r->prev = r->cur;
        r->cur = m->sel;
    }
    if (r->cur != -1) {
        if (menu_get_clock() - r->t > 25) {
            r->pos = 0;
            r->goal = 0;
        } else if (r->goal > 0) {
            r->pos = r->goal - r->goal * (menu_get_clock() - r->t) / 25;
        } else {
            r->pos = r->goal + -r->goal * (menu_get_clock() - r->t) / 25;
        }
    }
}
