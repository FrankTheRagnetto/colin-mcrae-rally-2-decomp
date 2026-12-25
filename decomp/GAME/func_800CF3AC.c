/* gfx_add_skid_marks - Lays new tyre marks behind the first car's wheels when they slide, or always on soft ground, and wipes out the old ones; in rain or snow they vanish much sooner, and none are laid at night. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, z, w; } P2;
typedef struct { s32 f0; s32 f4; P2 l; P2 r; u8 alpha; u32 surf : 4; } Sample;
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; Col c; } Surf;
typedef struct { u8 p0[0x890]; s32 gnd[4]; u8 p1[0xA4A - 0x8A0]; s16 sus[4]; u8 p2[0xAF6 - 0xA52]; u8 fAF6; u8 p3[0xD]; u8 on[4]; } Car;
extern const Col D_8005BDCC;
extern const V D_8005BDD0;
extern Surf D_800D8CE8[];
extern s8 D_800D8D28[];
extern s32 D_800D8D58;
extern s32 D_800D8D6C;
extern Car *D_800DE5D0[];
extern V D_800DEC38[][4];
extern u8 D_800DECA0[][4];
extern s32 D_800DED04[];
extern s32 D_800DED0C[][4];
extern u8 D_800DED20[][4];
extern s32 D_800DED28[][4];
extern s32 D_800E2D38[][4];
extern u8 D_800E2D48[][4];
extern Sample D_800E2D58[][4][28];
extern u8 D_800E3998[][4][28];
extern u8 D_800E3A38[][4];
extern V D_800E3A3C[][4];
s32 math_mul_fixed(s32, s32);
void math_cross_product(V *, V *, V *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_vector_length(V *);
u8 race_is_cheat_on(s32);
u8 track_is_night(void);
u8 car_has_narrow_tyres(Car *);
s32 car_get_wheel_slide(s32, s32);
u8 gfx_get_falling_weather(s32);
s32 gfx_get_rain_amount(s32);
Col *gfx_get_tyre_mark_color(s32, s32);
#define KIND(i) D_800D8CE8[D_800D8D28[i]]

void gfx_add_skid_marks(s32 arg0) {
    V v;
    Col c;
    Col d = D_8005BDCC;
    V up = D_8005BDD0;
    V p;
    s32 i, j, n, a, t; V *q4; V (*q3)[4];
    Car *car;
    Col *q;
    Sample *s, *e;
    u8 wet, surf;

    if (arg0 < 1) {
        if (arg0 == 0) {
            D_800D8D6C++;
        }
        wet = 0;
        if (!track_is_night()) {
            car = D_800DE5D0[arg0];
            if ((gfx_get_falling_weather(arg0) == 1 || gfx_get_falling_weather(arg0) == 2) && gfx_get_rain_amount(arg0) >= 0x3334) {
                wet = 1;
            }
            for (j = 0; j < 4; j++) {
                q = gfx_get_tyre_mark_color(arg0, j);
                if (q != 0) {
                    c = *q;
                } else {
                    c.r = 0;
                    c.g = 0xFF;
                    c.b = 0xFF;
                }
e = D_800E2D58[arg0][j]; for (i = 0; i < 28; e++, i++) { if (D_800E3998[arg0][j][i]) { e->f0++; if (wet) { if (e->f0 > D_800D8D58 * 4) { D_800E3998[arg0][j][i] = 0; e->alpha = 0; } } else { if (e->f0 > D_800D8D58 * 80) { D_800E3998[arg0][j][i] = 0; e->alpha = 0; } } } } }
            if (gfx_get_falling_weather(arg0) != 1 || gfx_get_rain_amount(arg0) < 0x3334) {
                for (j = 0; j < 4; j++) { s = &D_800E2D58[arg0][j][0]; 
                    if ((car->on[j] == 1 && D_800DED0C[arg0][j] >= 3 && D_800DED04[arg0] >= 2 && car->fAF6 == 1 && KIND(car->sus[j]).b0 == 1 && KIND(D_800DED28[arg0][j]).b0 == 1) ||
                        (car->on[j] == 1 && KIND(D_800DED28[arg0][j]).b1 && KIND(car->sus[j]).b1)) {
                        a = car_get_wheel_slide(arg0, j) >= 0x4CCC ? 0x10000 : 0;
                        if (KIND(car->sus[j]).b1 && car->on[j] && car->on[j ^ 2]) {
                            if (car->sus[j] == 0x19) { if (gfx_get_falling_weather(arg0) == 1) { math_mul_fixed(gfx_get_rain_amount(arg0), math_mul_fixed(0x20000, 0x6666)); } a = 0; } else { a = 0x8000; } }
surf = D_800D8D28[car->sus[j]];
                        if (a > 0 && (q3 = D_800DEC38, (*(V *)((arg0 * 48 + j * 12) + (u32)q3)).x != 0 || (*(V *)((arg0 * 48 + j * 12) + (u32)q3)).z != 0) && D_800DECA0[arg0][j] == 0) {
                            t = math_mul_fixed(a, 0xFF0000) >> 16;
                            if (t > 255) {
                                t = 255;
                            }
q4 = &D_800DEC38[arg0][j];
                            D_800E2D48[arg0][j] = 1;
                            n = D_800E2D38[arg0][j];
                            s = &D_800E2D58[arg0][j][n];
                            math_cross_product(&v, q4, &up);
                            math_divide_vector(&v, &v, math_vector_length(&v));
                            math_scale_vector(&v, &v, 0x1EB8);
                            if (v.x == 0 && v.z == 0) {
                                v.x = 0;
                            }
if (race_is_cheat_on(6)) { math_scale_vector(&v, &v, 0x28000);
                            p.x = D_800E3A3C[arg0][j].x + v.x;
                            p.y = D_800E3A3C[arg0][j].y + v.y;
                            p.z = D_800E3A3C[arg0][j].z + v.z;
                            s->l.x = p.x >> 11;
                            s->l.y = p.y >> 11;
                            s->l.z = p.z >> 11;
                            p.x = D_800E3A3C[arg0][j].x - v.x;
                            p.y = D_800E3A3C[arg0][j].y - v.y;
                            p.z = D_800E3A3C[arg0][j].z - v.z;
                            s->r.x = p.x >> 11;
                            s->r.y = p.y >> 11;
                            s->r.z = p.z >> 11;
} else { if (car_has_narrow_tyres(car)) math_scale_vector(&v, &v, 0x9999);
                            p.x = D_800E3A3C[arg0][j].x + v.x;
                            p.y = D_800E3A3C[arg0][j].y + v.y;
                            p.z = D_800E3A3C[arg0][j].z + v.z;
                            s->l.x = p.x >> 11;
                            s->l.y = p.y >> 11;
                            s->l.z = p.z >> 11;
                            p.x = D_800E3A3C[arg0][j].x - v.x;
                            p.y = D_800E3A3C[arg0][j].y - v.y;
                            p.z = D_800E3A3C[arg0][j].z - v.z;
                            s->r.x = p.x >> 11;
                            s->r.y = p.y >> 11;
                            s->r.z = p.z >> 11;
}
                            s->r.y = car->gnd[j] >> 11;
                            s->l.y = car->gnd[j] >> 11;
                            s->alpha = t;
                            s->f0 = 0;
                            s->surf = surf;
                            D_800E3998[arg0][j][n] = 1;
                            s->f4 = D_800D8D6C;
                            if (!KIND(car->sus[j]).b1) {
                                D_800DED20[arg0][j] = 1;
                                D_800E3A38[arg0][j] = 0;
                            } else {
                                D_800DED20[arg0][j] = 0;
                                D_800E3A38[arg0][j] = 1;
                            }
                            n = (D_800E2D38[arg0][j] + 1) % 28;
                            s = &D_800E2D58[arg0][j][n];
                            s->alpha = 0;
                        }
                    } else if (D_800DED20[arg0][j] || D_800E3A38[arg0][j]) {
                        D_800E2D48[arg0][j] = 1;
                    }
                }
            }
        }
    }
}
