/* gfx_update_sky_and_light - Before drawing a view, blends the sky, clouds and light between the start and the end of the stage by how far the car has gone, and brightens everything for a moment when lightning strikes. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Color;
typedef struct { s32 x, y, z; } V;
typedef struct {
    V v00, v0C, v18, v24, v30, v3C, v48, v54, v60;
    s32 s6C, s70, s74;
    V v78, v84;
    s32 s90, s94, s98, s9C, sA0, sA4, sA8, sAC, sB0;
} Sky;
typedef struct { Sky from, to; s32 blend, day; s16 next, prev; u8 tinted; } SkyState;
typedef struct { s32 pad[4]; s32 blend; s32 fog; u8 dirty; } View;
typedef struct { s32 kind; s32 pad[20]; s32 level; s32 rest[9]; } Zone;
typedef struct { s32 pad[10]; s32 now, last; } Clock;
typedef struct { s32 a, b; } Pair;
extern Color D_8005BDDC;
extern Clock D_800E3CD0;
extern SkyState D_800E4060;
extern s32 D_800E41C8;
extern u8 D_800E41D4;
extern View *D_800E4224;
extern Zone *D_800E422C;
extern u8 D_800E423C;
extern Color D_800E4240;
extern Pair D_800E4244;
extern Color D_800E425C;
u8 gfx_enable_background_fill(u8);
void gfx_set_horizon_color();
void gfx_set_cloud_layer_color();
void gfx_set_sky_rotation(s32, s32, s32);
void gfx_set_sky_flash_color(void *);
void gfx_set_sky_overlay_color(void *);
void gfx_stub_after_sky_colours();
void gfx_set_daylight_color(s32);
void gfx_set_background_color(s32, s32, s32, s32);
void sys_fill_memory(void *, s32, s32);
s32 math_mul_fixed(s32, s32);
s32 track_get_start_time_of_day(void);
void gfx_color_sky_dome(Color *, Color *, Color *, s32);
void gfx_set_sky_heights(s32, s32, s32);
void gfx_update_sun_direction(void);

#define MUL math_mul_fixed
#define VSUB(d, a_, b_) { (d).x = (a_).x - (b_).x; (d).y = (a_).y - (b_).y; (d).z = (a_).z - (b_).z; }
#define VADD(d, a_, b_) { (d).x = (a_).x + (b_).x; (d).y = (a_).y + (b_).y; (d).z = (a_).z + (b_).z; }
#define VMUL(d, a_, k) { (d).x = MUL((a_).x, k); (d).y = MUL((a_).y, k); (d).z = MUL((a_).z, k); }
#define LERPV(d, f) { VSUB(d, to->f, from->f); VMUL(d, d, D_800E4060.blend); VADD(d, d, from->f); }
#define LERP(f) (MUL(to->f - from->f, D_800E4060.blend) + from->f)
#define TORGB(c, v) { (c).r = (v).x >> 16; (c).g = (v).y >> 16; (c).b = (v).z >> 16; }
#define BRIGHT(c, n) if ((c) >= 256 - (n)) (c) = 0xFF; else (c) = (c) + (n);
#define LIGHTEN(c, n) { BRIGHT((c).r, n) BRIGHT((c).g, n) BRIGHT((c).b, n) }
#define BLACK(c) { sys_fill_memory(&(c), 0, 4); (c).a = 0xFF; }

void gfx_update_sky_and_light(s32 arg0)
{
    Color c10, c18, c20, c28, c30, c38, c40, c48, c50, c58, c60;
    V t, a, base, b, sun, shade;
    View *view;
    Zone *zone;
    Sky *from, *to;
    u8 flash;
    s32 level, glow, k;

    BLACK(c10);
    BLACK(c18);
    BLACK(c20);
    BLACK(c28);
    BLACK(c30);
    BLACK(c38);
    BLACK(c40);
    BLACK(c48);
    c50 = D_8005BDDC;
    c58 = D_8005BDDC;
    c60 = D_8005BDDC;
    view = &D_800E4224[arg0];
    zone = &D_800E422C[arg0];
    from = &D_800E4060.from;
    to = &D_800E4060.to;
    if (D_800E4060.tinted) gfx_set_background_color(1, D_800E425C.r, D_800E425C.g, D_800E425C.b);
    else gfx_enable_background_fill(0);
    if ((view->blend != D_800E4060.blend && D_800E3CD0.now != D_800E3CD0.last) || D_800E4060.prev != D_800E4060.next || view->dirty) {
        D_800E4060.blend = view->blend;
        view->dirty = 0;
        if (D_800E4060.blend > 0x10000) D_800E4060.blend = 0x10000;
        flash = 0;
        if (D_800E4060.next != -1 && zone->level > 0xCCCC) flash = zone->kind == 1;
        D_800E4060.day = to->sB0 - from->sB0;
        D_800E4060.day = MUL(D_800E4060.day, D_800E4060.blend);
        D_800E4060.day += from->sB0;
        LERPV(a, v00);
        LERPV(b, v0C);
        TORGB(c10, a);
        VADD(t, a, b);
        TORGB(c18, t);
        LERPV(sun, v18);
        TORGB(c28, sun);
        LERPV(t, v24);
        VMUL(t, t, 0x8000);
        TORGB(D_800E4240, t);
        D_800E4240.a = 1;
        glow = LERP(sAC);
        D_800E4244.a = MUL(glow, 0x66);
        D_800E4244.b = MUL(glow, 0x88);
        level = LERP(s9C);
        LERPV(t, v3C);
        k = MUL(LERP(sA4), 0xFF);
        if (k > 0x10000) k = 0x10000;
        VMUL(t, t, k);
        TORGB(c40, t);
        c40.a = 1;
        LERPV(t, v48);
        VMUL(t, t, MUL(0x3333, D_800E4060.day) + 0xCCCC);
        TORGB(c48, t);
        if (flash) LIGHTEN(c48, 0x37);
        base = t;
        LERPV(shade, v30);
        TORGB(c30, shade);
        k = LERP(sA0);
        VSUB(t, sun, shade);
        VMUL(t, t, MUL(k, level));
        VADD(t, t, shade);
        VSUB(t, t, base);
        VMUL(t, t, D_800E4060.day);
        VADD(t, base, t);
        TORGB(c38, t);
        LERPV(t, v84);
        k = MUL(LERP(s90), 0xFF);
        if (k > 0x10000) k = 0x10000;
        VMUL(t, t, k);
        TORGB(c60, t);
        c60.a = 1;
        if (flash) LIGHTEN(c30, 0x14);
        LERPV(t, v60);
        k = MUL(LERP(sA8), 0xFF);
        if (k > 0x10000) k = 0x10000;
        VMUL(t, t, k);
        TORGB(c20, t);
        c20.a = 1;
        LERPV(t, v54);
        VSUB(t, t, base);
        VMUL(t, t, D_800E4060.day);
        VADD(t, base, t);
        if (flash) {
            if (c40.a >= 0xC9) c50.a = 0xFA;
            else c50.a = c40.a + 0x32;
            level = 0x4CCC;
            c28.r = 0xFF; c28.g = 0xFF; c28.b = 0xFF; c28.a = 0xFF;
            c38.r = 0xFF; c38.g = 0xFF; c38.b = 0xFF; c38.a = 0xFF;
            t.x = 0xFF0000; t.y = 0xFF0000; t.z = 0xFF0000;
        } else {
            c50 = c40;
        }
        if (D_800E41D4 == 0 && (u16)track_get_start_time_of_day() < 0x834) {
            gfx_set_cloud_layer_color(&c40, &c50);
            gfx_color_sky_dome(&c10, &c18, &c28, level);
            gfx_set_horizon_color(&c30, &c38);
            gfx_set_sky_overlay_color(&c20);
            if (flash) {
                c58.r = 0x1E; c58.g = 0x1E; c58.b = 0x1E; c58.a = 1;
            } else {
                c58.r = 0; c58.g = 0; c58.b = 0; c58.a = 1;
            }
            gfx_set_sky_flash_color(&c58);
        }
        gfx_set_daylight_color((s32)&c48);
        gfx_set_sky_heights(MUL(to->s6C - from->s6C, D_800E41C8) + from->s6C, from->s70, from->s74);
        gfx_update_sun_direction();
    }
    gfx_set_sky_rotation(0, 0, view->fog);
    if (D_800E423C) D_800E423C = 0;
    gfx_stub_after_sky_colours(arg0);
}
