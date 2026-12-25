/* menu_init_stage_map - Sets up the map panel: window position, a marker for each stage that can be shown, no zoom, first stage chosen, and which six weather pictures go in the key. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad[0x1C]; Rect r; } Spr;
typedef struct { Spr *spr; Rect scr, uv, src; } Win;
typedef struct { s32 v[8]; } Row;
typedef struct { s16 x, y; } Pos;
typedef struct { s32 p0; Spr *spr; s32 x8[4]; Row row[4]; Pos pos[4]; u8 xA8[4]; } Set;
typedef struct { Row *row; s32 x4; Rect r; u8 p10[8]; s32 x18, x1C, x20, x24, x28, x2C, u0, u1, v0, v1, x40, x44, x48; u8 x4C, x4D; } Item;
extern s32 D_8007C818;
extern s32 D_8007C81C;
extern s32 D_8007C820[];
extern s32 D_8007C868;
extern Set D_8007C86C;
extern s8 D_8007C91C;
extern s32 D_8007C920;
extern Win D_8007C928;
extern Item D_8007C95C[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
u8 track_get_rally(void);
u8 track_get_stage(void);
s32 sys_get_clock_hundredths(void);
s32 race_count_stages_until_service(void);

typedef struct { s16 v; } S; typedef unsigned short u16;
static inline void offs(Rect *r, Rect *w) { r->x += w->x; r->y += w->y; }
static inline void init(Item *e, s32 k) { e->r.x = D_8007C86C.pos[k].x; e->row = &D_8007C86C.row[k]; e->r.y = D_8007C86C.pos[k].y; e->x4C = D_8007C86C.xA8[k]; }

void menu_init_stage_map(void) {
    s32 i, k;

    D_8007C928.scr.x = 28;
    D_8007C928.scr.y = 114;
    D_8007C928.scr.w = 256;
    D_8007C928.scr.h = 246;
    D_8007C928.spr = D_8007C86C.spr;
    D_8007C928.uv = D_8007C86C.spr->r;
    D_8007C928.src.x = 216;
    D_8007C928.src.y = 124;
    D_8007C928.src.w = 59;
    D_8007C928.src.h = 57;
    D_8007C928.uv.h = D_8007C928.scr.h;
    D_8007C868 = race_count_stages_until_service();
    for (i = 0; i < D_8007C868; i++) {
        Item *e = &D_8007C95C[i]; Rect *r;
        e->x1C = 0;
        e->x18 = 0;
        e->x20 = 0;
        e->x28 = 0;
        e->x2C = 0;
        e->x4D = 0;
        e->x24 = 0;
        e->x48 = 0;
        e->x44 = 0;
        e->x40 = 0;
        k = i + (track_get_stage() & 3);
        do { e->x4 = D_8007C86C.x8[k]; } while (0); e->r.x = D_8007C86C.pos[k].x; e->r.y = D_8007C86C.pos[k].y; e->row = D_8007C86C.row; e->row += k; e->x4C = D_8007C86C.xA8[k];e->r.x += D_8007C928.scr.x; e->r.y += D_8007C928.scr.y;

        e->r.w = 10;
        e->r.h = 9;
        e->u0 = math_mul_fixed(math_div_fixed((e->r.x - D_8007C928.scr.x) << 16, D_8007C928.scr.w << 16), D_8007C928.uv.w << 16) + (D_8007C928.uv.x << 16);
        e->u1 = math_mul_fixed(math_div_fixed((e->r.x + e->r.w - D_8007C928.scr.x) << 16, D_8007C928.scr.w << 16), D_8007C928.uv.w << 16) + (D_8007C928.uv.x << 16);
        e->v0 = math_mul_fixed(math_div_fixed((e->r.y - D_8007C928.scr.y) << 16, D_8007C928.scr.h << 16), D_8007C928.uv.h << 16) + (D_8007C928.uv.y << 16);
        e->v1 = math_mul_fixed(math_div_fixed((e->r.y + e->r.h - D_8007C928.scr.y) << 16, D_8007C928.scr.h << 16), D_8007C928.uv.h << 16) + (D_8007C928.uv.y << 16);
    }
    D_8007C91C = 0;
    D_8007C818 = sys_get_clock_hundredths();
    D_8007C920 = 0;
    if (track_get_rally() == 3) {
        D_8007C81C = 6;
        D_8007C820[0] = 0;
        D_8007C820[1] = 1;
        D_8007C820[2] = 2;
        D_8007C820[3] = 6;
        D_8007C820[4] = 7;
        D_8007C820[5] = 8;
    } else {
        D_8007C81C = 6;
        D_8007C820[0] = 0;
        D_8007C820[1] = 1;
        D_8007C820[2] = 2;
        D_8007C820[3] = 3;
        D_8007C820[4] = 4;
        D_8007C820[5] = 5;
    }
}
