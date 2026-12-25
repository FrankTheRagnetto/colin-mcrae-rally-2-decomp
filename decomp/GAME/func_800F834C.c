/* hud_draw_stage_map - Draws the small stage map on the race screen with a coloured dot for each car and the player's number next to each human's dot. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; } G;
typedef struct { u8 p[0x20]; s16 w, h; } Tex;
typedef struct { Col col[6]; Tex *t18, *t1C; } Map;
typedef struct { u8 p[0x2A4]; Vec pos; } Car;
extern G *D_80049A00;
extern Col D_8005B8D0;
extern u8 D_8005B948[];
extern Col D_800D7238;
extern Vec D_800F88A4;
extern s32 D_800F88B0;
extern Col hud_map_car_colours[];
extern Tex *D_800F6AF0;
extern Tex *D_800F6AF4;
#define T18 D_800F6AF0
#define T1C D_800F6AF4
void sys_fill_memory(void *, s32, s32);
s32 race_get_game_mode(void);
s32 gfx_is_split_stacked(void);
s32 race_get_view_count(void);
s32 math_mul_fixed(s32, s32);
Car *car_get(s32);
static __inline__ s32 PX(Vec *v, Rect *a) { return (math_mul_fixed(math_mul_fixed(v->x, D_800F88B0) + 0x8000, a->w << 16) + (a->x << 16)) >> 16; }
static __inline__ s32 PY(Vec *v, Rect *a) { return (math_mul_fixed(math_mul_fixed(-v->z, D_800F88B0) + 0x8000, a->h << 16) + (a->y << 16)) >> 16; }
static __inline__ s16 I1(s32 a) { return a >> 16; }
static __inline__ s32 I2(s32 a) { return a >> 16; }
#define MX(k) ((math_mul_fixed(math_mul_fixed(k, D_800F88B0) + 0x8000, a.w << 16) + (a.x << 16)) >> 16)
#define MY(k) ((math_mul_fixed(math_mul_fixed(k, D_800F88B0) + 0x8000, a.h << 16) + (a.y << 16)) >> 16)
s16 car_get_count(void);
void gfx_draw_picture_part(Tex *, Rect *, Rect *, Col *, s32, s32);
void sprintf();
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);

static __inline__ u8 Show(void) {
    if (((u8)race_get_view_count() < 2 || (u8)race_is_taking_turns() || (u8)race_get_game_mode() == 4) && !(u8)race_is_knockout_human_duel()) {
        return 0;
    }
    return 1;
}

void hud_draw_stage_map(s32 arg0, s16 *arg1) {
    Rect a;
    Rect b;
    Col col = D_8005B8D0;
    Vec v;
    u8 buf[8];
    Rect s2;
    Rect s1;
    s32 i;
    s32 x, y;
    u8 split;
    u8 show;

    sys_fill_memory(&s2, 0, 8);
    sys_fill_memory(&s1, 0, 8);
    if (T1C == 0) return;
    s1.w = T1C->w - 1;
    s1.h = T1C->h - 1;
    s2.w = T18->w - 1;
    s2.h = T18->h - 1;
show = Show();
if (show) {
split = 0;
if ((u8)gfx_is_split_stacked()) {
split = 1;
if ((u8)race_get_game_mode() == 5) return;
if ((u8)race_get_game_mode() == 6) return;
if ((u8)race_get_game_mode() == 7) return;
}
} else {
split = 0;
}
    a.x = *arg1 + (D_80049A00->w * 0x731 >> 16);
    a.w = D_80049A00->w * 0x3F9E >> 16;
    a.w = s1.w;
    if (split && arg0 == 0) {
        a.y = -D_80049A00->h / 2 + (D_80049A00->h * 0x9724 >> 16);
    } else {
        a.y = D_80049A00->h * 0x9724 >> 16;
    }
    a.h = D_80049A00->h * 0x5319 >> 16;
    a.h = s1.h;
    gfx_draw_picture_part(T1C, &s1, &a, &col, 0, 0);
    for (i = car_get_count() - 1; i >= 0; i--) {
        v.x = car_get(i)->pos.x - D_800F88A4.x;
        v.y = car_get(i)->pos.y - D_800F88A4.y;
        v.z = car_get(i)->pos.z - D_800F88A4.z;
        x = (math_mul_fixed(math_mul_fixed(v.x, D_800F88B0) + 0x8000, a.w << 16) + (a.x << 16)) >> 16;
        y = (math_mul_fixed(math_mul_fixed(-v.z, D_800F88B0) + 0x8000, a.h << 16) + (a.y << 16)) >> 16;
        b.x = x - 5;
        b.y = y - 5;
        b.w = 10;
        b.h = 10;
        gfx_draw_picture_part(T18, &s2, &b, (Col *)hud_map_car_colours + i, 0, 0);
    }
    for (i = 0; i < (u8)race_get_view_count(); i++) {
        sprintf(buf, D_8005B948, i + 1);
        v.x = car_get(i)->pos.x - D_800F88A4.x;
        v.y = car_get(i)->pos.y - D_800F88A4.y;
        v.z = car_get(i)->pos.z - D_800F88A4.z;
        x = (math_mul_fixed(math_mul_fixed(v.x, D_800F88B0) + 0x8000, a.w << 16) + (a.x << 16)) >> 16;
        y = (math_mul_fixed(math_mul_fixed(-v.z, D_800F88B0) + 0x8000, a.h << 16) + (a.y << 16)) >> 16;
        x -= 2;
        y += 5;
        text_draw_string(0, buf, x, y, &D_800D7238, 0x12);
    }
}
