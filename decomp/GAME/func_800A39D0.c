/* gfx_update_car_lamps - Sets one car's lamps every picture: headlights, brake lights, reversing lights, broken ones off, flashing indicators after damage, and their reflection on the road. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z; s8 n[3]; s8 p[7]; } P16;
typedef struct { u8 p0[0x78]; P16 *p[15]; u8 p1[0x29C - 0xB4]; s32 f29C; } Obj;
typedef struct { V3 off, dir; s32 f18, k; u8 type; u8 p21[3]; u16 m, v; } Lamp;
typedef struct { s32 f0, f4, f8, fC; } Light;
typedef struct {
    u8 p0[0x244]; V3 pos; u8 p1[0x448 - 0x250]; V3 up; u8 p2[0x890 - 0x454]; s32 gnd;
    u8 p3[0xA4A - 0x894]; s16 sus[4]; u8 p4[0xABA - 0xA52]; s8 id; u8 p5[0x33]; u8 aAEE, aAEF, aAF0; u8 p6[4]; u8 aAF5;
} Car;
extern s32 D_800D7288;
extern Light *D_800DE86C[][20];
extern s32 *D_800DEA4C[];
extern s32 D_800DEA64[];
extern Lamp *D_800DEA7C[];
extern u8 D_800DEA94[];
s32 math_mul_fixed(s32, s32);
u8 race_has_rival_cars(void);
void gfx_move_glow(Light *, V3 *, V3 *);
void gfx_switch_glow(Light *, s8);
void gfx_set_glow_ground(Light *, V3 *, V3 *, s32);
void gfx_set_glow_brightness(Light *, s32);
void car_set_lights(s32, u8, u8, s32);
void car_get_lamp_brightness(s32, s32 *, s32 *, s32);
void car_get_broken_lamps(u8 *, u8 *, Car *);
Obj *car_get_damage_record(s32);
void car_get_body_point(Obj *, s32, s32, V3 *);
u8 car_is_damage_enabled(Car *);
s32 gfx_get_road_reflection_strength(s32, s32);
s32 trk_get_wetness_at_car(Car *);

void gfx_update_car_lamps(Car *arg0) {
    V3 g, a, b, d;
    s32 pw[11];
    u8 l, r;
    s32 i, k, t;
    Obj *o;
    Lamp *lamp;
    Light *li;

    o = car_get_damage_record(arg0->id);
    if (arg0->aAF5) {
        car_set_lights(arg0->id, 0, 0, 2);
        car_set_lights(arg0->id, 0, 0, 8);
        for (i = 0; i < *D_800DEA4C[arg0->id]; i++) {
            gfx_switch_glow(D_800DE86C[arg0->id][i], 0);
        }
        return;
    }
    car_get_broken_lamps(&l, &r, arg0);
    if (arg0->aAEE) {
        car_set_lights(arg0->id, l == 0, r == 0, 2);
    } else {
        car_set_lights(arg0->id, 0, 0, 2);
    }
    if (arg0->aAF0) {
        car_set_lights(arg0->id, l == 0, r == 0, 8);
    } else {
        car_set_lights(arg0->id, 0, 0, 8);
    }
    if (arg0->aAEF) {
        car_set_lights(arg0->id, l == 0, r == 0, 1);
    } else {
        car_set_lights(arg0->id, 0, 0, 1);
    }
    if (o->f29C >= 0x4CCD) {
        t = D_800DEA64[arg0->id];
        D_800DEA64[arg0->id] = t + D_800D7288;
        if (D_800DEA64[arg0->id] > 0x140000) {
            D_800DEA64[arg0->id] = 0;
        }
        if (D_800DEA64[arg0->id] == 0) {
            car_set_lights(arg0->id, 0, 0, 4);
        }
        if (t < 0xA0000 && D_800DEA64[arg0->id] >= 0xA0000) {
            car_set_lights(arg0->id, l == 0, r == 0, 4);
        }
    }
    if (!race_has_rival_cars()) {
        car_get_lamp_brightness(arg0->id, &pw[0], &pw[1], 1);
        car_get_lamp_brightness(arg0->id, &pw[2], &pw[3], 3);
        car_get_lamp_brightness(arg0->id, &pw[4], &pw[5], 2);
        car_get_lamp_brightness(arg0->id, &pw[6], &pw[7], 0);
        if (arg0->aAEF && D_800DEA94[arg0->id]) {
            if (!arg0->aAEE) {
                pw[0] = 0x8000;
                pw[1] = 0x8000;
            } else {
                if (pw[0] < 0x8000) {
                    pw[0] = 0x8000;
                }
                if (pw[1] < 0x8000) {
                    pw[1] = 0x8000;
                }
            }
            if (l) {
                pw[0] = 0;
            }
            if (r) {
                pw[1] = 0;
            }
        }
        pw[9] = pw[10] = 0;
        if (arg0->aAEF) {
            pw[8] = 0x10000;
        } else {
            pw[8] = 0;
        }
        g = arg0->pos;
        g.y = arg0->gnd;
        for (i = 0; i < *D_800DEA4C[arg0->id]; i++) {
            lamp = &D_800DEA7C[arg0->id][i];
            li = D_800DE86C[arg0->id][i];
            if (li != 0) {
                if (pw[lamp->type] == 0) {
                    gfx_switch_glow(li, 0);
                } else {
                    gfx_switch_glow(li, 1);
                    gfx_set_glow_brightness(li, math_mul_fixed(pw[lamp->type], lamp->k));
                }
                k = 0;
                if (li->f4 < 0) {
                    k = 2;
                }
                if (li->fC < 0) {
                    k++;
                }
                gfx_set_glow_ground(li, &g, &arg0->up, gfx_get_road_reflection_strength(arg0->sus[k], trk_get_wetness_at_car(arg0)));
                if (car_is_damage_enabled(arg0)) {
                    a.x = o->p[lamp->m][lamp->v].x << 11;
                    a.y = o->p[lamp->m][lamp->v].y << 11;
                    a.z = o->p[lamp->m][lamp->v].z << 11;
                    car_get_body_point(o, lamp->m, lamp->v, &b);
                    d.x = b.x - a.x;
                    d.y = b.y - a.y;
                    d.z = b.z - a.z;
                    d.x += lamp->off.x;
                    d.y += lamp->off.y;
                    d.z += lamp->off.z;
                    gfx_move_glow(li, &d, &lamp->dir);
                }
            }
        }
    }
}
